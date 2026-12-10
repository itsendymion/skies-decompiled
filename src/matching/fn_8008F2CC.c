typedef signed int s32;
typedef signed short s16;

typedef struct Fn8008F2CCNode {
    void *field_0;
    struct Fn8008F2CCNode *next;
    void *field_8;
    void *field_C;
    s16 key;
} Fn8008F2CCNode;

/* Returns the first node from `node` (not null-checked) whose s16 key
   equals (s16)key, or null. The nine unrolled steps before the self-call
   are retail's bounded recursion unrolling. */
Fn8008F2CCNode *battle_keyed_node_find(Fn8008F2CCNode *node, s32 key_arg) {
    s32 key = (s16)key_arg;

    if (node->key == key) {
        return node;
    }
    node = node->next;
    if (node == 0) {
        return 0;
    }
    if (node->key == key) {
        return node;
    }
    node = node->next;
    if (node == 0) {
        return 0;
    }
    if (node->key == key) {
        return node;
    }
    node = node->next;
    if (node == 0) {
        return 0;
    }
    if (node->key == key) {
        return node;
    }
    node = node->next;
    if (node == 0) {
        return 0;
    }
    if (node->key == key) {
        return node;
    }
    node = node->next;
    if (node == 0) {
        return 0;
    }
    if (node->key == key) {
        return node;
    }
    node = node->next;
    if (node == 0) {
        return 0;
    }
    if (node->key == key) {
        return node;
    }
    node = node->next;
    if (node == 0) {
        return 0;
    }
    if (node->key == key) {
        return node;
    }
    node = node->next;
    if (node == 0) {
        return 0;
    }
    if (node->key == key) {
        return node;
    }
    node = node->next;
    if (node == 0) {
        return 0;
    }
    return battle_keyed_node_find(node, key_arg);
}
