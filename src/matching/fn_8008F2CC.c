typedef signed int s32;
typedef signed short s16;

typedef struct BattleKeyedNodeFindNode {
    void *field_0;
    struct BattleKeyedNodeFindNode *next;
    void *field_8;
    void *field_C;
    s16 key;
} BattleKeyedNodeFindNode;

/* Returns the first node from `node` (not null-checked) whose s16 key
   equals (s16)key, or null. The nine unrolled steps before the self-call
   are retail's bounded recursion unrolling. */
BattleKeyedNodeFindNode *battle_keyed_node_find(BattleKeyedNodeFindNode *node, s32 key_arg) {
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
