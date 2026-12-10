typedef struct DVDQueue {
    struct DVDQueue *next;
    struct DVDQueue *previous;
} DVDQueue;

extern DVDQueue WaitingQueue_80318138[4];

void __DVDClearWaitingQueue(void)
{
    unsigned int index;
    DVDQueue *queue;

    for (index = 0; index < 4; ++index) {
        queue = &WaitingQueue_80318138[index];
        queue->next = queue;
        queue->previous = queue;
    }
}
