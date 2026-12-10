typedef struct Fn8002FEB0Node Fn8002FEB0Node;

struct Fn8002FEB0Node {
    void *callback;
    void *argument;
    Fn8002FEB0Node *previous;
    Fn8002FEB0Node *next;
    int flags;
};

typedef struct Fn8002FEB0Globals {
    unsigned char pad_00[0xC4];
    Fn8002FEB0Node *head;
} Fn8002FEB0Globals;

extern Fn8002FEB0Globals battle_state;
extern void arena_allocate_filled(void *out, int size, int value);

void battle_deferred_queue_append(void *callback, void *argument, int flags) {
    Fn8002FEB0Globals *global = &battle_state;
    Fn8002FEB0Node **head = &global->head;
    Fn8002FEB0Node *tail = *head;
    Fn8002FEB0Node *node;

    if (tail == 0) {
        arena_allocate_filled(head, sizeof(Fn8002FEB0Node), 0);
        (*head)->callback = callback;
        (*head)->argument = argument;
        (*head)->flags = flags;
        return;
    }

    for (;;) {
        Fn8002FEB0Node *next = tail->next;

        if (next == 0) {
            break;
        }
        tail = next;
    }

    arena_allocate_filled(&node, sizeof(Fn8002FEB0Node), 0);
    tail->next = node;
    node->previous = tail;
    node->callback = callback;
    node->argument = argument;
    node->flags = flags;
}
