typedef unsigned int u32;

typedef struct ArenaFreeAllList0CloneNode {
    void *value_00;
    char pad_04[0x14];
    struct ArenaFreeAllList0CloneNode *next_18;
} ArenaFreeAllList0CloneNode;

extern u32 arena_list_heads[];
extern void arena_free_tracked(u32 *head, void *value);

void arena_free_all_list0_clone(void) {
    ArenaFreeAllList0CloneNode *node = (ArenaFreeAllList0CloneNode *)arena_list_heads[0];

    while (node != 0) {
        ArenaFreeAllList0CloneNode *next = node->next_18;
        arena_free_tracked(&arena_list_heads[0], node->value_00);
        node = next;
    }
    arena_list_heads[0] = 0;
}
