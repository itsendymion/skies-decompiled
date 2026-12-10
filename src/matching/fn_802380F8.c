typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned long long u64;
typedef double f64;
typedef int BOOL;

typedef struct OSContext {
    u32 generalPurposeRegisters[32];
    u32 conditionRegister;
    u32 linkRegister;
    u32 countRegister;
    u32 integerExceptionRegister;
    f64 floatingPointRegisters[32];
    u64 floatingPointStatus;
    u32 savedInstructionAddress;
    u32 savedMachineState;
    u16 mode;
    u16 state;
    u32 graphicsQuantizationRegisters[8];
    f64 pairedSingleRegisters[32];
} OSContext;

typedef struct OSThread OSThread;
typedef struct OSThreadQueue OSThreadQueue;
typedef struct OSMutex OSMutex;

struct OSThreadQueue {
    OSThread *head;
    OSThread *tail;
};

struct OSMutex {
    OSThreadQueue queue;
    OSThread *owner;
};

struct OSThread {
    OSContext context;
    u16 state;
    u16 attributes;
    s32 suspend;
    s32 priority;
    s32 basePriority;
    void *exitValue;
    OSThreadQueue *queue;
    OSThread *next;
    OSThread *previous;
    OSThreadQueue joinQueue;
    OSMutex *waitingMutex;
};

extern OSThreadQueue RunQueue_803175D8[32];
extern volatile u32 RunQueueBits_80347980;
extern volatile s32 RunQueueHint_80347984;
extern OSThread *__OSCurrentThread : 0x800000E4;

extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);
extern void fn_802377F8(OSThread *thread);
extern s32 fn_80237860(OSThread *thread);
extern OSThread *fn_8023789C(OSThread *thread, s32 priority);
extern void SelectThread_80237A5C(BOOL yield);

static inline void Reschedule(void) {
    if (RunQueueHint_80347984 != 0) {
        SelectThread_80237A5C(0);
    }
}

static inline void UpdatePriority(OSThread *thread) {
    while (1) {
        s32 priority;

        if (thread->suspend > 0) {
            break;
        }
        priority = fn_80237860(thread);
        if (thread->priority == priority) {
            break;
        }
        thread = fn_8023789C(thread, priority);
        if (thread == 0) {
            break;
        }
    }
}

static inline void SetRun(OSThread *thread) {
    OSThread *tail;

    thread->queue = &RunQueue_803175D8[thread->priority];
    tail = thread->queue->tail;
    if (tail == 0) {
        thread->queue->head = thread;
    } else {
        tail->next = thread;
    }
    thread->previous = tail;
    thread->next = 0;
    thread->queue->tail = thread;
    RunQueueBits_80347980 |= 1U << (31 - thread->priority);
    RunQueueHint_80347984 = 1;
}

s32 fn_802380F8(OSThread *thread) {
    BOOL enabled;
    s32 suspendCount;

    enabled = OSDisableInterrupts();
    suspendCount = thread->suspend++;
    if (suspendCount == 0) {
        switch (thread->state) {
        case 2:
            RunQueueHint_80347984 = 1;
            thread->state = 1;
            break;
        case 1:
            fn_802377F8(thread);
            break;
        case 4: {
            OSThread *next = thread->next;
            OSThread *previous = thread->previous;

            if (next == 0) {
                thread->queue->tail = previous;
            } else {
                next->previous = previous;
            }
            if (previous == 0) {
                thread->queue->head = next;
            } else {
                previous->next = next;
            }

            thread->priority = 32;
            {
                OSThread *tail = thread->queue->tail;

                if (tail == 0) {
                    thread->queue->head = thread;
                } else {
                    tail->next = thread;
                }
                thread->previous = tail;
                thread->next = 0;
                thread->queue->tail = thread;
            }
            if (thread->waitingMutex != 0) {
                UpdatePriority(thread->waitingMutex->owner);
            }
            break;
        }
        }
        Reschedule();
    }
    OSRestoreInterrupts(enabled);
    return suspendCount;
}

void fn_80238268(OSThreadQueue *queue) {
    OSThread *thread;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    thread = __OSCurrentThread;
    thread->state = 4;
    thread->queue = queue;
    {
        OSThread *next = queue->head;

        while (next != 0 && next->priority <= thread->priority) {
            next = next->next;
        }
        if (next == 0) {
            OSThread *tail = queue->tail;

            if (tail == 0) {
                queue->head = thread;
            } else {
                tail->next = thread;
            }
            thread->previous = tail;
            thread->next = 0;
            queue->tail = thread;
        } else {
            OSThread *previous;

            thread->next = next;
            previous = next->previous;
            next->previous = thread;
            thread->previous = previous;
            if (previous == 0) {
                queue->head = thread;
            } else {
                previous->next = thread;
            }
        }
    }
    RunQueueHint_80347984 = 1;
    Reschedule();
    OSRestoreInterrupts(enabled);
}

void fn_80238354(OSThreadQueue *queue) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    while (queue->head != 0) {
        OSThread *thread = queue->head;
        OSThread *next = thread->next;

        if (next == 0) {
            queue->tail = 0;
        } else {
            next->previous = 0;
        }
        queue->head = next;
        thread->state = 1;
        if (thread->suspend <= 0) {
            SetRun(thread);
        }
    }
    Reschedule();
    OSRestoreInterrupts(enabled);
}
