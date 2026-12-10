typedef unsigned int u32;

typedef struct DVDQueue {
    struct DVDQueue *next;
    struct DVDQueue *previous;
} DVDQueue;

extern DVDQueue WaitingQueue_80318138[4];
extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

int __DVDPushWaitingQueue(int priority, DVDQueue *command) {
    u32 enabled = OSDisableInterrupts();
    DVDQueue *queue = &WaitingQueue_80318138[priority];

    queue->previous->next = command;
    command->previous = queue->previous;
    command->next = queue;
    queue->previous = command;

    OSRestoreInterrupts(enabled);
    return 1;
}
