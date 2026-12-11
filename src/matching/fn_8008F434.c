typedef struct BattleKeyedListTailNode {
    void *field_00;
    struct BattleKeyedListTailNode *next_04;
} BattleKeyedListTailNode;

BattleKeyedListTailNode *battle_keyed_list_tail(BattleKeyedListTailNode *node) {
    if (node->next_04 == 0) {
        return node;
    }
    return battle_keyed_list_tail(node->next_04);
}
