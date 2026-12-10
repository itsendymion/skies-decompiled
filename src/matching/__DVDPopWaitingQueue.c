typedef unsigned int u32;

typedef struct DVDQueue {
    struct DVDQueue *next;
    struct DVDQueue *previous;
} DVDQueue;

extern DVDQueue WaitingQueue_80318138[4];
extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

DVDQueue *__DVDPopWaitingQueue(void) {
    u32 enabled = OSDisableInterrupts();
    int priority;

    for (priority = 0; priority < 4; ++priority) {
        if (WaitingQueue_80318138[priority].next !=
            &WaitingQueue_80318138[priority]) {
            DVDQueue *command;

            OSRestoreInterrupts(enabled);
            enabled = OSDisableInterrupts();
            command = WaitingQueue_80318138[priority].next;
            WaitingQueue_80318138[priority].next = command->next;
            command->next->previous = &WaitingQueue_80318138[priority];
            OSRestoreInterrupts(enabled);
            command->next = 0;
            command->previous = 0;
            return command;
        }
    }

    OSRestoreInterrupts(enabled);
    return 0;
}
