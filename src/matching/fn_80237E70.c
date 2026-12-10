typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef int BOOL;

typedef struct OSThread OSThread;
typedef struct OSThreadQueue OSThreadQueue;
typedef struct OSMutex OSMutex;
typedef struct OSMutexQueue OSMutexQueue;

struct OSThreadQueue {
    OSThread *head;
    OSThread *tail;
};

struct OSMutex {
    OSThreadQueue queue;
    OSThread *thread;
    s32 count;
    OSMutex *next;
    OSMutex *prev;
};

struct OSMutexQueue {
    OSMutex *head;
    OSMutex *tail;
};

struct OSThread {
    char context[0x2C8];
    u16 state;
    u16 attr;
    s32 suspend;
    s32 priority;
    s32 base;
    void *value;
    OSThreadQueue *queue;
    OSThread *next;
    OSThread *prev;
    OSThreadQueue queueJoin;
    OSMutex *mutex;
    OSMutexQueue queueMutex;
    OSThread *nextActive;
    OSThread *prevActive;
};

extern OSThreadQueue RunQueue_803175D8[32];
extern volatile u32 RunQueueBits_80347980;
extern volatile s32 RunQueueHint_80347984;
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);
extern s32 fn_80237860(OSThread *thread);
extern OSThread *fn_8023789C(OSThread *thread, s32 priority);
extern void SelectThread(BOOL yield);

static inline s32 EffectivePriority(OSThread *thread)
{
    s32 priority = thread->base;
    OSMutex *mutex = thread->queueMutex.head;

    while (mutex != 0) {
        OSThread *blocked = mutex->queue.head;
        if (blocked != 0 && blocked->priority < priority) {
            priority = blocked->priority;
        }
        mutex = mutex->next;
    }
    return priority;
}

static inline void SetRun(OSThread *thread)
{
    OSThread *tail;

    thread->queue = &RunQueue_803175D8[thread->priority];
    tail = thread->queue->tail;
    if (tail == 0) {
        thread->queue->head = thread;
    } else {
        tail->next = thread;
    }
    thread->prev = tail;
    thread->next = 0;
    thread->queue->tail = thread;
    RunQueueBits_80347980 |= 1U << (31 - thread->priority);
    RunQueueHint_80347984 = 1;
}

s32 fn_80237E70(OSThread *thread)
{
    BOOL enabled;
    s32 suspendCount;

    enabled = OSDisableInterrupts();
    suspendCount = thread->suspend--;
    if (thread->suspend < 0) {
        thread->suspend = 0;
    } else if (thread->suspend == 0) {
        switch (thread->state) {
        case 1:
            thread->priority = EffectivePriority(thread);
            SetRun(thread);
            break;
        case 4: {
            OSThread *next = thread->next;
            OSThread *previous = thread->prev;

            if (next == 0) {
                thread->queue->tail = previous;
            } else {
                next->prev = previous;
            }
            if (previous == 0) {
                thread->queue->head = next;
            } else {
                previous->next = next;
            }

            thread->priority = EffectivePriority(thread);
            {
                OSThread *scan = thread->queue->head;

                while (scan != 0 && scan->priority <= thread->priority) {
                    scan = scan->next;
                }
                if (scan == 0) {
                    OSThread *tail = thread->queue->tail;
                    if (tail == 0) {
                        thread->queue->head = thread;
                    } else {
                        tail->next = thread;
                    }
                    thread->prev = tail;
                    thread->next = 0;
                    thread->queue->tail = thread;
                } else {
                    OSThread *before;
                    thread->next = scan;
                    before = scan->prev;
                    scan->prev = thread;
                    thread->prev = before;
                    if (before == 0) {
                        thread->queue->head = thread;
                    } else {
                        before->next = thread;
                    }
                }
            }
            if (thread->mutex != 0) {
                OSThread *owner = thread->mutex->thread;
                do {
                    s32 priority;
                    if (owner->suspend > 0) {
                        break;
                    }
                    priority = fn_80237860(owner);
                    if (owner->priority == priority) {
                        break;
                    }
                    owner = fn_8023789C(owner, priority);
                } while (owner != 0);
            }
            break;
        }
        default:
            break;
        }

        if (RunQueueHint_80347984) {
            SelectThread(0);
        }
    }
    OSRestoreInterrupts(enabled);
    return suspendCount;
}
