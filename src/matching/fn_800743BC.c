typedef signed short s16;

typedef struct BattleNinjaTreeCopyToArrayNode BattleNinjaTreeCopyToArrayNode;

struct BattleNinjaTreeCopyToArrayNode {
    char pad_00[0x2C];
    BattleNinjaTreeCopyToArrayNode *child_2c;
    BattleNinjaTreeCopyToArrayNode *sibling_30;
};

/* Copies the tree rooted at node into output in preorder, advancing *count per node and
   redirecting each copied non-null child/sibling link to the slot its subtree lands in. */
void battle_ninja_tree_copy_to_array(BattleNinjaTreeCopyToArrayNode *output, BattleNinjaTreeCopyToArrayNode *node, s16 *count) {
    s16 index = *count;
    s16 next = index + 1;
    BattleNinjaTreeCopyToArrayNode *copy = &output[index];

    *copy = *node;
    *count = next;
    if (node->child_2c != 0) {
        copy->child_2c = &output[*count];
        battle_ninja_tree_copy_to_array(output, node->child_2c, count);
    }
    if (node->sibling_30 != 0) {
        copy->sibling_30 = &output[*count];
        battle_ninja_tree_copy_to_array(output, node->sibling_30, count);
    }
}
