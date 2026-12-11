typedef struct BattleNinjaTreeShowOrHideNode BattleNinjaTreeShowOrHideNode;

struct BattleNinjaTreeShowOrHideNode {
    unsigned int flags_00;
    void *field_04;
    char pad_08[0x24];
    BattleNinjaTreeShowOrHideNode *child_2c;
    BattleNinjaTreeShowOrHideNode *child_30;
};

/* Recursively shows (enabled != 0) or hides (enabled == 0) a node tree:
   clears or sets bit 8 of word 0 on every node with an attachment (+0x04),
   then visits the +0x2C and +0x30 links. Only the low byte of `enabled`
   is tested. */
void battle_ninja_tree_show_or_hide(BattleNinjaTreeShowOrHideNode *node, int enabled) {
    if (node->field_04 != 0) {
        if ((enabled & 0xFF) == 0) {
            node->flags_00 |= 8;
        } else {
            node->flags_00 = node->flags_00 & 0xFFFFFFF7;
        }
    }

    if (node->child_2c != 0) {
        battle_ninja_tree_show_or_hide(node->child_2c, enabled);
    }
    if (node->child_30 != 0) {
        battle_ninja_tree_show_or_hide(node->child_30, enabled);
    }
}
