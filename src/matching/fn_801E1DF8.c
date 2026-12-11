typedef signed int s32;
typedef unsigned int u32;

typedef struct ArenaMoveToListNode {
    void *item_00;
    char pad_04[0x0C];
    u32 list_10;
    struct ArenaMoveToListNode *previous_14;
    struct ArenaMoveToListNode *next_18;
} ArenaMoveToListNode;

extern ArenaMoveToListNode *arena_list_heads[3];
extern s32 arena_list2_live_count;

void arena_move_to_list(u32 list, void *item)
{
    u32 i;
    ArenaMoveToListNode *node;
    ArenaMoveToListNode **head;

    for (i = 0; i < 3; i++) {
        if (list == i) {
            continue;
        }
        for (node = arena_list_heads[i]; node != 0; node = node->next_18) {
            if (node->item_00 == item) {
                if (i == 2) {
                    arena_list2_live_count++;
                }
                head = &arena_list_heads[i];
                if (node->previous_14 == 0) {
                    *head = node->next_18;
                    if (node->next_18 != 0) {
                        node->next_18->previous_14 = 0;
                    }
                } else {
                    node->previous_14->next_18 = node->next_18;
                }
                if (node->next_18 != 0) {
                    node->next_18->previous_14 = node->previous_14;
                }
                node->list_10 = list;
                if (arena_list_heads[list] != 0) {
                    arena_list_heads[list]->previous_14 = node;
                }
                node->previous_14 = 0;
                node->next_18 = arena_list_heads[list];
                arena_list_heads[list] = node;
                return;
            }
        }
    }
}
