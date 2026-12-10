typedef struct Fn800DBF5CNode Fn800DBF5CNode;

struct Fn800DBF5CNode {
    void *field_00;
    void *field_04;
    char pad_08[0x24];
    Fn800DBF5CNode *child_2c;
    Fn800DBF5CNode *sibling_30;
};

void model_tree_count_nodes(Fn800DBF5CNode *node, unsigned int *count)
{
    ++*count;

    if (node->child_2c != 0) {
        model_tree_count_nodes(node->child_2c, count);
    }
    if (node->sibling_30 != 0) {
        model_tree_count_nodes(node->sibling_30, count);
    }
}
