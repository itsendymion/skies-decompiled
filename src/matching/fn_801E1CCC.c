typedef unsigned int u32;

typedef struct Node801E1CCC {
    void *value_00;
    char pad_04[0x14];
    struct Node801E1CCC *next_18;
} Node801E1CCC;

extern u32 arena_list_heads[];
extern void arena_free_tracked(u32 *head, void *value);

void arena_free_all_list1(void) {
    Node801E1CCC *next;
    u32 *head = &arena_list_heads[1];
    Node801E1CCC *node = (Node801E1CCC *)*head;

    while (node != 0) {
        next = node->next_18;
        arena_free_tracked(head, node->value_00);
        node = next;
    }
    *head = 0;
}
