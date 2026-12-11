typedef unsigned int u32;

typedef struct ArenaFreeAllList0Node {
    void *value_00;
    char pad_04[0x14];
    struct ArenaFreeAllList0Node *next_18;
} ArenaFreeAllList0Node;

extern u32 arena_list_heads[];
extern void arena_free_tracked(u32 *head, void *value);

void arena_free_all_list0(void) {
    ArenaFreeAllList0Node *node = (ArenaFreeAllList0Node *)arena_list_heads[0];

    while (node != 0) {
        ArenaFreeAllList0Node *next = node->next_18;
        arena_free_tracked(&arena_list_heads[0], node->value_00);
        node = next;
    }
    arena_list_heads[0] = 0;
}
