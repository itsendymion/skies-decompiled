typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;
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
typedef struct OSMutex OSMutex;

typedef struct OSThreadQueue {
    OSThread *head;
    OSThread *tail;
} OSThreadQueue;

typedef struct OSMutexQueue {
    OSMutex *head;
    OSMutex *tail;
} OSMutexQueue;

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
    OSMutexQueue ownedMutexes;
    OSThread *nextActive;
    OSThread *previousActive;
    u8 *stackBase;
    u32 *stackEnd;
    s32 error;
    void *specific[2];
};

typedef struct ThreadState {
    OSThreadQueue runQueue[32];
    OSThread idleThread;
    OSThread defaultThread;
    OSContext idleContext;
} ThreadState;

extern ThreadState RunQueue_803175D8;
extern void (*SwitchThreadCallback_80346890)(OSThread *, OSThread *);
extern volatile u32 RunQueueBits_80347980;
extern volatile u32 RunQueueHint_80347984;
extern s32 Reschedule_80347988;
extern OSThread *__OSCurrentThread : 0x800000E4;

extern OSContext *fn_80233538(void);
extern u32 fn_80233544(OSContext *context);
extern void OSSetCurrentContext(OSContext *context);
extern void OSLoadContext(OSContext *context);
extern void OSClearContext(OSContext *context);
extern BOOL OSEnableInterrupts(void);
extern BOOL OSDisableInterrupts(void);

static inline void SetRun(OSThread *thread, OSThreadQueue *runQueue)
{
    OSThread *tail;

    thread->queue = &runQueue[thread->priority];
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

static inline void OSSetCurrentThread(OSThread *thread)
{
    SwitchThreadCallback_80346890(__OSCurrentThread, thread);
    __OSCurrentThread = thread;
}

static inline OSThread *OSGetCurrentThread(void)
{
    return __OSCurrentThread;
}

static inline void SwitchThread(OSThread *thread)
{
    OSSetCurrentThread(thread);
    OSSetCurrentContext(&thread->context);
    OSLoadContext(&thread->context);
}

OSThread *SelectThread_80237A5C(BOOL yield)
{
    OSContext *currentContext;
    OSThread *currentThread;
    OSThread *nextThread;
    OSThread *followingThread;
    s32 priority;
    OSThreadQueue *queue;
    ThreadState *threadState = &RunQueue_803175D8;
    OSThreadQueue *runQueue = threadState->runQueue;

    if (0 < Reschedule_80347988) {
        return 0;
    }

    currentContext = fn_80233538();
    currentThread = OSGetCurrentThread();
    if (currentContext != &currentThread->context) {
        return 0;
    }

    if (currentThread != 0) {
        if (currentThread->state == 2) {
            if (!yield) {
                priority = __cntlzw(RunQueueBits_80347980);
                if (currentThread->priority <= priority) {
                    return 0;
                }
            }
            currentThread->state = 1;
            SetRun(currentThread, runQueue);
        }

        if (!(currentThread->context.state & 2) && fn_80233544(&currentThread->context)) {
            return 0;
        }
    }

    OSSetCurrentThread(0);
    if (RunQueueBits_80347980 == 0) {
        OSSetCurrentContext(&threadState->idleContext);
        do {
            OSEnableInterrupts();
            while (RunQueueBits_80347980 == 0) {
            }
            OSDisableInterrupts();
        } while (RunQueueBits_80347980 == 0);
        OSClearContext(&threadState->idleContext);
    }

    RunQueueHint_80347984 = 0;
    priority = __cntlzw(RunQueueBits_80347980);
    queue = &runQueue[priority];
    nextThread = queue->head;
    followingThread = nextThread->next;
    if (followingThread == 0) {
        queue->tail = 0;
    } else {
        followingThread->previous = 0;
    }
    queue->head = followingThread;
    if (queue->head == 0) {
        RunQueueBits_80347980 &= ~(1U << (31 - priority));
    }
    nextThread->queue = 0;
    nextThread->state = 2;
    SwitchThread(nextThread);
    return nextThread;
}
