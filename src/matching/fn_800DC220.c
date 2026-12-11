typedef unsigned char u8;
typedef float f32;

typedef struct NodeTreeWritePositionsNode NodeTreeWritePositionsNode;

struct NodeTreeWritePositionsNode {
    u8 pad_00[0x08];
    f32 x_08;
    f32 y_0C;
    f32 z_10;
    u8 pad_14[0x18];
    NodeTreeWritePositionsNode *child_2C;
    NodeTreeWritePositionsNode *sibling_30;
};

/* Writes the position of every node in the child/sibling tree, pre-order,
 * as consecutive float triples. *output ends on the last triple written.
 * Two recursion levels are spelled out; no capacity check. */
void node_tree_write_positions(NodeTreeWritePositionsNode *node, f32 **output) {
    NodeTreeWritePositionsNode *child;
    NodeTreeWritePositionsNode *grandchild;
    NodeTreeWritePositionsNode *grandchild2;
    NodeTreeWritePositionsNode *grandchild3;
    NodeTreeWritePositionsNode *grandchild4;

    (*output)[0] = node->x_08;
    (*output)[1] = node->y_0C;
    (*output)[2] = node->z_10;

    if (node->child_2C != 0) {
        *output += 3;
        child = node->child_2C;
        (*output)[0] = child->x_08;
        (*output)[1] = child->y_0C;
        (*output)[2] = child->z_10;

        if (child->child_2C != 0) {
            *output += 3;
            grandchild = child->child_2C;
            (*output)[0] = grandchild->x_08;
            (*output)[1] = grandchild->y_0C;
            (*output)[2] = grandchild->z_10;
            if (grandchild->child_2C != 0) {
                *output += 3;
                node_tree_write_positions(grandchild->child_2C, output);
            }
            if (grandchild->sibling_30 != 0) {
                *output += 3;
                node_tree_write_positions(grandchild->sibling_30, output);
            }
        }
        if (child->sibling_30 != 0) {
            *output = *output + 3;
            grandchild2 = child->sibling_30;
            (*output)[0] = grandchild2->x_08;
            (*output)[1] = grandchild2->y_0C;
            (*output)[2] = grandchild2->z_10;
            if (grandchild2->child_2C != 0) {
                *output += 3;
                node_tree_write_positions(grandchild2->child_2C, output);
            }
            if (grandchild2->sibling_30 != 0) {
                *output += 3;
                node_tree_write_positions(grandchild2->sibling_30, output);
            }
        }
    }

    if (node->sibling_30 != 0) {
        *output = *output + 3;
        child = node->sibling_30;
        (*output)[0] = child->x_08;
        (*output)[1] = child->y_0C;
        (*output)[2] = child->z_10;

        if (child->child_2C != 0) {
            *output = *output + 3;
            grandchild3 = child->child_2C;
            (*output)[0] = grandchild3->x_08;
            (*output)[1] = grandchild3->y_0C;
            (*output)[2] = grandchild3->z_10;
            if (grandchild3->child_2C != 0) {
                *output += 3;
                node_tree_write_positions(grandchild3->child_2C, output);
            }
            if (grandchild3->sibling_30 != 0) {
                *output += 3;
                node_tree_write_positions(grandchild3->sibling_30, output);
            }
        }
        if (child->sibling_30 != 0) {
            *output = *output + 3;
            grandchild4 = child->sibling_30;
            (*output)[0] = grandchild4->x_08;
            (*output)[1] = grandchild4->y_0C;
            (*output)[2] = grandchild4->z_10;
            if (grandchild4->child_2C != 0) {
                *output += 3;
                node_tree_write_positions(grandchild4->child_2C, output);
            }
            if (grandchild4->sibling_30 != 0) {
                *output += 3;
                node_tree_write_positions(grandchild4->sibling_30, output);
            }
        }
    }
}
