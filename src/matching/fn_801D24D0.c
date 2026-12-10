typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct Vec3f801D24D0 {
    f32 x;
    f32 y;
    f32 z;
} Vec3f801D24D0;

typedef struct Fn801D24D0Node Fn801D24D0Node;

struct Fn801D24D0Node {
    void *value_00;
    s16 field_04;
    s16 selector_06;
    Vec3f801D24D0 position_08;
    s32 rotation_14[3];
    Vec3f801D24D0 scale_20;
    Fn801D24D0Node *child_2C;
    Fn801D24D0Node *next_30;
};

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_current_translate(Vec3f801D24D0 *position);
extern void render_matrix_current_rotate_euler(s32 *rotation, s32 repeat_z);
extern void render_matrix_current_scale(Vec3f801D24D0 *scale);
extern s32 render_matrix_push_copy(void *source);
extern s32 render_matrix_invert(void *matrix);
extern void render_matrix_transform_point(s32 matrix, Vec3f801D24D0 *input,
                         Vec3f801D24D0 *output);
extern void render_matrix_pop(void);

s32 model_probe_map_point(Vec3f801D24D0 *output, Vec3f801D24D0 *input,
                Fn801D24D0Node *node, s16 *selector) {
    Vec3f801D24D0 transformed;
    s32 found;

    found = 0;
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_current_translate(&node->position_08);
    render_matrix_current_rotate_euler(node->rotation_14, 0);
    render_matrix_current_scale(&node->scale_20);

    if (selector[25] == node->selector_06) {
        if (node->value_00 != 0) {
            render_matrix_push_copy((char *)node->value_00 + 0x18);
            render_matrix_invert(0);
            render_matrix_transform_point(0, input, &transformed);
            render_matrix_pop();
            render_matrix_transform_point(0, &transformed, output);
            found = 1;
        }
    }

    if (found == 0 && node->child_2C != 0) {
        found = model_probe_map_point(output, input, node->child_2C, selector);
    }

    render_matrix_pop();

    if (found == 0 && node->next_30 != 0) {
        found = model_probe_map_point(output, input, node->next_30, selector);
    }

    return found;
}
