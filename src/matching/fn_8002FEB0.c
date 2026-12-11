typedef struct BattleDeferredQueueAppendNode BattleDeferredQueueAppendNode;

struct BattleDeferredQueueAppendNode {
    void *callback;
    void *argument;
    BattleDeferredQueueAppendNode *previous;
    BattleDeferredQueueAppendNode *next;
    int flags;
};

typedef struct BattleDeferredQueueAppendGlobals {
    unsigned char pad_00[0xC4];
    BattleDeferredQueueAppendNode *head;
} BattleDeferredQueueAppendGlobals;

extern BattleDeferredQueueAppendGlobals battle_state;
extern void arena_allocate_filled(void *out, int size, int value);

void battle_deferred_queue_append(void *callback, void *argument, int flags) {
    BattleDeferredQueueAppendGlobals *global = &battle_state;
    BattleDeferredQueueAppendNode **head = &global->head;
    BattleDeferredQueueAppendNode *tail = *head;
    BattleDeferredQueueAppendNode *node;

    if (tail == 0) {
        arena_allocate_filled(head, sizeof(BattleDeferredQueueAppendNode), 0);
        (*head)->callback = callback;
        (*head)->argument = argument;
        (*head)->flags = flags;
        return;
    }

    for (;;) {
        BattleDeferredQueueAppendNode *next = tail->next;

        if (next == 0) {
            break;
        }
        tail = next;
    }

    arena_allocate_filled(&node, sizeof(BattleDeferredQueueAppendNode), 0);
    tail->next = node;
    node->previous = tail;
    node->callback = callback;
    node->argument = argument;
    node->flags = flags;
}
