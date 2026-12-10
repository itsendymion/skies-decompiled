typedef unsigned int u32;
typedef int s32;

typedef struct OSThread OSThread;

typedef struct OSRunQueue {
    OSThread *head;
    OSThread *tail;
} OSRunQueue;

struct OSThread {
    char pad_0[0x2D0];
    s32 priority;
    char pad_2D4[8];
    OSRunQueue *queue;
    OSThread *next;
    OSThread *prev;
};

extern u32 RunQueueBits_80347980;

void fn_802377F8(OSThread *thread) {
    OSThread *next = thread->next;
    OSRunQueue *queue = thread->queue;
    OSThread *prev = thread->prev;

    if (next == 0) {
        queue->tail = prev;
    } else {
        next->prev = prev;
    }

    if (prev == 0) {
        queue->head = next;
    } else {
        prev->next = next;
    }

    if (queue->head == 0) {
        RunQueueBits_80347980 &= ~(1U << (31 - thread->priority));
    }

    thread->queue = 0;
}
