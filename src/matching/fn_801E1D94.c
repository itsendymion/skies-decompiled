typedef unsigned int u32;

typedef struct Node801E1D94 {
    void *value_00;
    char pad_04[0x14];
    struct Node801E1D94 *next_18;
} Node801E1D94;

extern u32 arena_list_heads[];
extern void arena_free_tracked(u32 *head, void *value);

void arena_free_all_list0_clone(void) {
    Node801E1D94 *node = (Node801E1D94 *)arena_list_heads[0];

    while (node != 0) {
        Node801E1D94 *next = node->next_18;
        arena_free_tracked(&arena_list_heads[0], node->value_00);
        node = next;
    }
    arena_list_heads[0] = 0;
}
