typedef signed short s16;

typedef struct BattleNinjaTreeCountObjectsNode {
    char pad_00[0x2C];
    struct BattleNinjaTreeCountObjectsNode *child_2c;
    struct BattleNinjaTreeCountObjectsNode *child_30;
} BattleNinjaTreeCountObjectsNode;

void battle_ninja_tree_count_objects(BattleNinjaTreeCountObjectsNode *node, s16 *count) {
    *count += 1;
    if (node->child_2c != 0) {
        battle_ninja_tree_count_objects(node->child_2c, count);
    }
    if (node->child_30 != 0) {
        battle_ninja_tree_count_objects(node->child_30, count);
    }
}
