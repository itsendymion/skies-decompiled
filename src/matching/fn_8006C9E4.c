typedef unsigned char u8;
typedef unsigned short u16;

typedef struct BattleNinjaTreeFindNumberedNodeNode BattleNinjaTreeFindNumberedNodeNode;

struct BattleNinjaTreeFindNumberedNodeNode {
    u8 pad_00[0x2C];
    /* +0x2C first child, +0x30 next sibling */
    BattleNinjaTreeFindNumberedNodeNode *child;
    BattleNinjaTreeFindNumberedNodeNode *next;
};

/* Recursive preorder walker for ninja_tree_nth_node_preorder: counts nodes in *index and
   records the node reached when *index equals target. */
void battle_ninja_tree_find_numbered_node(
    BattleNinjaTreeFindNumberedNodeNode *node,
    u16 target,
    u16 *index,
    BattleNinjaTreeFindNumberedNodeNode **out
) {
    if (target == *index) {
        if (*out == 0) {
            *out = node;
        }
    } else {
        (*index)++;
        if (node->child != 0) {
            battle_ninja_tree_find_numbered_node(node->child, target, index, out);
        }
        if (node->next != 0) {
            battle_ninja_tree_find_numbered_node(node->next, target, index, out);
        }
    }
}
