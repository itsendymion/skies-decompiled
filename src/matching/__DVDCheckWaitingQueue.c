typedef unsigned int u32;

typedef struct DVDQueue {
    struct DVDQueue *next;
    struct DVDQueue *previous;
} DVDQueue;

extern DVDQueue WaitingQueue_80318138[4];
extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

int __DVDCheckWaitingQueue(void) {
    u32 enabled = OSDisableInterrupts();
    int index;

    for (index = 0; index < 4; ++index) {
        DVDQueue *queue = &WaitingQueue_80318138[index];

        if (queue->next != queue) {
            OSRestoreInterrupts(enabled);
            return 1;
        }
    }

    OSRestoreInterrupts(enabled);
    return 0;
}
