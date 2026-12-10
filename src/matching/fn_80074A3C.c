typedef struct Fn80074A3CNode Fn80074A3CNode;

struct Fn80074A3CNode {
    void *field_00;
    void *field_04;
    char pad_08[0x24];
    Fn80074A3CNode *child_2c;
    Fn80074A3CNode *child_30;
};

void battle_ninja_tree_first_model(Fn80074A3CNode *node, Fn80074A3CNode **out)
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
