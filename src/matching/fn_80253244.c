typedef unsigned int u32;

typedef struct Fn80253244List {
    u32 base_00;
    u32 head_04;
    u32 tail_08;
} Fn80253244List;

typedef struct Fn80253244Node {
    u32 prev_00;
    u32 next_04;
} Fn80253244Node;

void fn_80253244(Fn80253244List *list, u32 offset) {
    u32 base = list->base_00;
    Fn80253244Node *node = (Fn80253244Node *)(offset + base);

    if (offset == 0) {
        return;
    }

    if (node->prev_00 != 0) {
        *(u32 *)(node->prev_00 + base + 4) = node->next_04;
    } else {
        list->head_04 = node->next_04;
    }

    if (node->next_04 != 0) {
        *(u32 *)(node->next_04 + list->base_00) = node->prev_00;
    } else {
        list->tail_08 = node->prev_00;
    }

    node->prev_00 = 0;
    node->next_04 = 0;
}
