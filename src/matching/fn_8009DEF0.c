typedef signed int s32;
typedef float f32;

typedef struct NinjaTreeExtentNode NinjaTreeExtentNode;

struct NinjaTreeExtentNode {
    void *value_00;
    void *value_04;
    f32 value_08;
    f32 value_0c;
    f32 value_10;
    s32 value_14;
    s32 value_18;
    s32 value_1c;
    f32 value_20;
    f32 value_24;
    f32 value_28;
    NinjaTreeExtentNode *child_2c;
    NinjaTreeExtentNode *child_30;
};

extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_scale(void *matrix, f32 x, f32 y, f32 z);
extern void matrix_stack_pop(void *matrix);
extern f32 chunk_model_extent(void *owner, void *matrix, void *value, void *vector);

#define PROCESS_NODE(current) \
    do { \
        f32 value; \
        render_matrix_set_identity(matrix); \
        render_matrix_translate(matrix, (current)->value_08, (current)->value_0c, \
                    (current)->value_10); \
        render_matrix_rotate_zyx(matrix, (current)->value_14, (current)->value_18, \
                    (current)->value_1c); \
        render_matrix_scale(matrix, (current)->value_20, (current)->value_24, \
                    (current)->value_28); \
        if ((current)->value_04 != 0) { \
            value = chunk_model_extent(owner, matrix, (current)->value_04, vector); \
            if (value > best) { \
                best = value; \
            } \
        } \
    } while (0)

f32 ninja_tree_extent(f32 best, void *owner, void *matrix,
                NinjaTreeExtentNode *node, void *vector) {
    NinjaTreeExtentNode *child_2c;
    NinjaTreeExtentNode *child_30;
    NinjaTreeExtentNode *child;

    PROCESS_NODE(node);

    child_2c = node->child_2c;
    if (child_2c != 0) {
        NinjaTreeExtentNode *right;

        PROCESS_NODE(child_2c);
        child = child_2c->child_2c;
        if (child != 0) {
            PROCESS_NODE(child);
            if (child->child_2c != 0) {
                best = ninja_tree_extent(best, owner, matrix, child->child_2c, vector);
            }
            matrix_stack_pop(matrix);
            if (child->child_30 != 0) {
                best = ninja_tree_extent(best, owner, matrix, child->child_30, vector);
            }
        }

        matrix_stack_pop(matrix);

        right = child_2c->child_30;
        if (right != 0) {
            PROCESS_NODE(right);
            if (right->child_2c != 0) {
                best = ninja_tree_extent(best, owner, matrix, right->child_2c, vector);
            }
            matrix_stack_pop(matrix);
            if (right->child_30 != 0) {
                best = ninja_tree_extent(best, owner, matrix, right->child_30, vector);
            }
        }

    }

    matrix_stack_pop(matrix);

    child_30 = node->child_30;
    if (child_30 != 0) {
        NinjaTreeExtentNode *right;

        PROCESS_NODE(child_30);
        child = child_30->child_2c;
        if (child != 0) {
            PROCESS_NODE(child);
            if (child->child_2c != 0) {
                best = ninja_tree_extent(best, owner, matrix, child->child_2c, vector);
            }
            matrix_stack_pop(matrix);
            if (child->child_30 != 0) {
                best = ninja_tree_extent(best, owner, matrix, child->child_30, vector);
            }
        }

        matrix_stack_pop(matrix);

        right = child_30->child_30;
        if (right != 0) {
            PROCESS_NODE(right);
            if (right->child_2c != 0) {
                best = ninja_tree_extent(best, owner, matrix, right->child_2c, vector);
            }
            matrix_stack_pop(matrix);
            if (right->child_30 != 0) {
                best = ninja_tree_extent(best, owner, matrix, right->child_30, vector);
            }
        }
    }

    return best;
}
