typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;

typedef struct OSThread OSThread;
typedef struct OSRunQueue OSRunQueue;
typedef struct OSMutex OSMutex;

struct OSRunQueue {
    OSThread *head;
    OSThread *tail;
};

struct OSMutex {
    OSRunQueue queue;
    OSThread *thread;
};

struct OSThread {
    char pad_0[0x2C8];
    u16 state;
    char pad_2CA[0x6];
    s32 priority;
    char pad_2D4[0x8];
    OSRunQueue *queue;
    OSThread *next;
    OSThread *prev;
    char pad_2E8[0x8];
    OSMutex *mutex;
};

extern OSRunQueue RunQueue_803175D8[32];
extern volatile u32 RunQueueBits_80347980;
extern volatile u32 RunQueueHint_80347984;

extern void fn_802377F8(OSThread *thread);

OSThread *fn_8023789C(OSThread *thread, s32 priority) {
    switch (thread->state) {
    case 1: {
        OSThread *tail;

        fn_802377F8(thread);
        thread->priority = priority;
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
        break;
    }
    case 4: {
        OSThread *next = thread->next;
        OSThread *prev = thread->prev;
        OSRunQueue *queue;
        OSThread *scan;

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

        thread->priority = priority;
        queue = thread->queue;
        scan = queue->head;
        while (scan != 0 && scan->priority <= thread->priority) {
            scan = scan->next;
        }

        if (scan == 0) {
            OSThread *tail = queue->tail;

            if (tail == 0) {
                queue->head = thread;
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

        if (thread->mutex != 0) {
            return thread->mutex->thread;
        }
        break;
    }
    case 2:
        RunQueueHint_80347984 = 1;
        thread->priority = priority;
        break;
    default:
        break;
    }

    return 0;
}
