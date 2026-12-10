typedef signed short s16;

typedef struct Node {
    s16 first00;
    s16 second02;
    int field04;
    struct Node *next08;
} Node;

extern int battle_kind_sub_match(s16, s16, int, int);
extern s16 battle_match_dispatch_with_selectors(void *, int, int, int, Node *, int);

s16 battle_match_dispatch_list_nodes(void *object, int first, int second, int third, void *list) {
    Node *node = list;
    s16 result = 0;

    if (list == 0) {
        return battle_match_dispatch_with_selectors(object, first, second, third, 0, 0);
    }

    while (node != 0) {
        if (battle_kind_sub_match(node->first00, node->second02, first, second) != 0) {
            result += battle_match_dispatch_with_selectors(object, first, second, third, node, 0);
        }
        node = node->next08;
    }

    return result;
}
