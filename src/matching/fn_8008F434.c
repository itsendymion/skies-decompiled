typedef struct Fn8008F434Node {
    void *field_00;
    struct Fn8008F434Node *next_04;
} Fn8008F434Node;

Fn8008F434Node *battle_keyed_list_tail(Fn8008F434Node *node) {
    if (node->next_04 == 0) {
        return node;
    }
    return battle_keyed_list_tail(node->next_04);
}
