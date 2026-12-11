typedef struct BattleNinjaTreeFirstModelNode BattleNinjaTreeFirstModelNode;

struct BattleNinjaTreeFirstModelNode {
    void *field_00;
    void *field_04;
    char pad_08[0x24];
    BattleNinjaTreeFirstModelNode *child_2c;
    BattleNinjaTreeFirstModelNode *child_30;
};

void battle_ninja_tree_first_model(BattleNinjaTreeFirstModelNode *node, BattleNinjaTreeFirstModelNode **out)
{
    if (node->field_04 != 0) {
        *out = node;
        return;
    }

    if (node->child_2c != 0) {
        battle_ninja_tree_first_model(node->child_2c, out);
    }
    if (node->child_30 != 0) {
        battle_ninja_tree_first_model(node->child_30, out);
    }
}
