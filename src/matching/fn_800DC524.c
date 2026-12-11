typedef float f32;

typedef struct ModelTreeSetPositionsPoint {
    f32 x;
    f32 y;
    f32 z;
} ModelTreeSetPositionsPoint;

typedef struct ModelTreeSetPositionsNode ModelTreeSetPositionsNode;

struct ModelTreeSetPositionsNode {
    unsigned char pad_00[0x08];
    ModelTreeSetPositionsPoint position;
    unsigned char pad_14[0x18];
    ModelTreeSetPositionsNode *left;
    ModelTreeSetPositionsNode *right;
};

typedef struct ModelTreeSetPositionsCursor {
    ModelTreeSetPositionsPoint *values;
} ModelTreeSetPositionsCursor;

void model_tree_set_positions(ModelTreeSetPositionsNode *node, ModelTreeSetPositionsCursor *cursor) {
    ModelTreeSetPositionsNode *left;
    ModelTreeSetPositionsNode *right;
    ModelTreeSetPositionsNode *left_child;
    ModelTreeSetPositionsNode *right_child;
    ModelTreeSetPositionsNode *left_child2;
    ModelTreeSetPositionsNode *right_child2;

    node->position.x = cursor->values->x;
    node->position.y = cursor->values->y;
    node->position.z = cursor->values->z;

    if (node->left != 0) {
        cursor->values++;
        left = node->left;
        left->position.x = cursor->values->x;
        left->position.y = cursor->values->y;
        left->position.z = cursor->values->z;

        if (left->left != 0) {
            cursor->values++;
            left_child = left->left;
            left_child->position.x = cursor->values->x;
            left_child->position.y = cursor->values->y;
            left_child->position.z = cursor->values->z;
            if (left_child->left != 0) {
                cursor->values++;
                model_tree_set_positions(left_child->left, cursor);
            }
            if (left_child->right != 0) {
                cursor->values++;
                model_tree_set_positions(left_child->right, cursor);
            }
        }
        if (left->right != 0) {
            cursor->values++;
            right_child = left->right;
            right_child->position.x = cursor->values->x;
            right_child->position.y = cursor->values->y;
            right_child->position.z = cursor->values->z;
            if (right_child->left != 0) {
                cursor->values++;
                model_tree_set_positions(right_child->left, cursor);
            }
            if (right_child->right != 0) {
                cursor->values++;
                model_tree_set_positions(right_child->right, cursor);
            }
        }
    }

    if (node->right != 0) {
        cursor->values++;
        right = node->right;
        right->position.x = cursor->values->x;
        right->position.y = cursor->values->y;
        right->position.z = cursor->values->z;

        if (right->left != 0) {
            cursor->values++;
            left_child2 = right->left;
            left_child2->position.x = cursor->values->x;
            left_child2->position.y = cursor->values->y;
            left_child2->position.z = cursor->values->z;
            if (left_child2->left != 0) {
                cursor->values++;
                model_tree_set_positions(left_child2->left, cursor);
            }
            if (left_child2->right != 0) {
                cursor->values++;
                model_tree_set_positions(left_child2->right, cursor);
            }
        }
        if (right->right != 0) {
            cursor->values++;
            right_child2 = right->right;
            right_child2->position.x = cursor->values->x;
            right_child2->position.y = cursor->values->y;
            right_child2->position.z = cursor->values->z;
            if (right_child2->left != 0) {
                cursor->values++;
                model_tree_set_positions(right_child2->left, cursor);
            }
            if (right_child2->right != 0) {
                cursor->values++;
                model_tree_set_positions(right_child2->right, cursor);
            }
        }
    }
}
