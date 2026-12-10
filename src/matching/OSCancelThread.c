typedef signed int s32;
typedef unsigned short u16;
typedef int BOOL;

typedef struct OSThread OSThread;
typedef struct OSThreadQueue OSThreadQueue;
typedef struct OSMutex OSMutex;

struct OSThreadQueue {
    OSThread *head;
    OSThread *tail;
};

struct OSMutex {
    OSThreadQueue queue;
    OSThread *thread;
};

struct OSThread {
    char context[0x2C8];
    u16 state;
    u16 attr;
    s32 suspend;
    s32 priority;
    s32 base;
    void *val;
    OSThreadQueue *queue;
    OSThread *next;
    OSThread *prev;
    OSThreadQueue queueJoin;
    OSMutex *mutex;
    OSThreadQueue queueMutex;
    OSThread *nextActive;
    OSThread *prevActive;
};

extern volatile s32 RunQueueHint_80347984;
extern OSThreadQueue __OSActiveThreadQueue : 0x800000DC;

extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);
extern void OSClearContext(void *context);
extern void fn_802377F8(OSThread *thread);
extern s32 fn_80237860(OSThread *thread);
extern OSThread *fn_8023789C(OSThread *thread, s32 priority);
extern void fn_802360F0(OSThread *thread);
extern void fn_80238354(OSThreadQueue *queue);
extern void SelectThread(BOOL yield);

void OSCancelThread(OSThread *thread)
{
    BOOL enabled;

    enabled = OSDisableInterrupts();

    switch (thread->state) {
    case 1:
        if (!(0 < thread->suspend)) {
            fn_802377F8(thread);
        }
        break;
    case 2:
        RunQueueHint_80347984 = 1;
        break;
    case 4: {
        OSThread *next = thread->next;
        OSThread *prev = thread->prev;

        if (next == 0) {
            thread->queue->tail = prev;
        } else {
            next->prev = prev;
        }
        if (prev == 0) {
            thread->queue->head = next;
        } else {
            prev->next = next;
        }

        thread->queue = 0;
        if (!(0 < thread->suspend) && thread->mutex) {
            OSThread *owner = thread->mutex->thread;

            do {
                s32 priority;
                if (0 < owner->suspend) {
                    break;
                }
                priority = fn_80237860(owner);
                if (owner->priority == priority) {
                    break;
                }
                owner = fn_8023789C(owner, priority);
            } while (owner);
        }
        break;
    }
    default:
        OSRestoreInterrupts(enabled);
        return;
    }

    OSClearContext(&thread->context);
    if (thread->attr & 1) {
        OSThread *next = thread->nextActive;
        OSThread *prev = thread->prevActive;

        if (next == 0) {
            __OSActiveThreadQueue.tail = prev;
        } else {
            next->prevActive = prev;
        }
        if (prev == 0) {
            __OSActiveThreadQueue.head = next;
        } else {
            prev->nextActive = next;
        }
        thread->state = 0;
    } else {
        thread->state = 8;
    }

    fn_802360F0(thread);
    fn_80238354(&thread->queueJoin);

    if (RunQueueHint_80347984) {
        SelectThread(0);
    }
    OSRestoreInterrupts(enabled);
}
