typedef float f32;

typedef struct Fn800DC524Point {
    f32 x;
    f32 y;
    f32 z;
} Fn800DC524Point;

typedef struct Fn800DC524Node Fn800DC524Node;

struct Fn800DC524Node {
    unsigned char pad_00[0x08];
    Fn800DC524Point position;
    unsigned char pad_14[0x18];
    Fn800DC524Node *left;
    Fn800DC524Node *right;
};

typedef struct Fn800DC524Cursor {
    Fn800DC524Point *values;
} Fn800DC524Cursor;

void model_tree_set_positions(Fn800DC524Node *node, Fn800DC524Cursor *cursor) {
    Fn800DC524Node *left;
    Fn800DC524Node *right;
    Fn800DC524Node *left_child;
    Fn800DC524Node *right_child;
    Fn800DC524Node *left_child2;
    Fn800DC524Node *right_child2;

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
