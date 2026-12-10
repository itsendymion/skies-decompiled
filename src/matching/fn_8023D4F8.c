typedef unsigned int u32;

typedef struct Queue {
    struct Queue *next;
    struct Queue *previous;
} Queue;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

int fn_8023D4F8(Queue *block)
{
    u32 enabled = OSDisableInterrupts();
    Queue *previous = block->previous;
    Queue *next = block->next;

    if (previous == 0 || next == 0) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    previous->next = next;
    next->previous = previous;
    OSRestoreInterrupts(enabled);
    return 1;
}
