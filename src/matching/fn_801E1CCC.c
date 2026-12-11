typedef unsigned int u32;

typedef struct ArenaFreeAllList1Node {
    void *value_00;
    char pad_04[0x14];
    struct ArenaFreeAllList1Node *next_18;
} ArenaFreeAllList1Node;

extern u32 arena_list_heads[];
extern void arena_free_tracked(u32 *head, void *value);

void arena_free_all_list1(void) {
    ArenaFreeAllList1Node *next;
    u32 *head = &arena_list_heads[1];
    ArenaFreeAllList1Node *node = (ArenaFreeAllList1Node *)*head;

    while (node != 0) {
        next = node->next_18;
        arena_free_tracked(head, node->value_00);
        node = next;
    }
    *head = 0;
}
