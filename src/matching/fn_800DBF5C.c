typedef struct ModelTreeCountNodesNode ModelTreeCountNodesNode;

struct ModelTreeCountNodesNode {
    void *field_00;
    void *field_04;
    char pad_08[0x24];
    ModelTreeCountNodesNode *child_2c;
    ModelTreeCountNodesNode *sibling_30;
};

void model_tree_count_nodes(ModelTreeCountNodesNode *node, unsigned int *count)
{
    ++*count;

    if (node->child_2c != 0) {
        model_tree_count_nodes(node->child_2c, count);
    }
    if (node->sibling_30 != 0) {
        model_tree_count_nodes(node->sibling_30, count);
    }
}
