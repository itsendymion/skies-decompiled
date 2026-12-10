typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Node Node;

struct Node {
    u32 flags;
    u8 unknown[0x28];
    Node *left;
    Node *right;
};

void battle_ninja_tree_apply_mask(Node *node, u32 mask, u8 operation) {
    switch (operation) {
    case 0:
        node->flags |= mask;
        break;
    case 1:
        node->flags &= mask;
        break;
    case 2:
        node->flags ^= mask;
        break;
    }

    if (node->left != 0) {
        battle_ninja_tree_apply_mask(node->left, mask, operation);
    }
    if (node->right != 0) {
        battle_ninja_tree_apply_mask(node->right, mask, operation);
    }
}
