typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct ModelProbeMapPointVec3f {
    f32 x;
    f32 y;
    f32 z;
} ModelProbeMapPointVec3f;

typedef struct ModelProbeMapPointNode ModelProbeMapPointNode;

struct ModelProbeMapPointNode {
    void *value_00;
    s16 field_04;
    s16 selector_06;
    ModelProbeMapPointVec3f position_08;
    s32 rotation_14[3];
    ModelProbeMapPointVec3f scale_20;
    ModelProbeMapPointNode *child_2C;
    ModelProbeMapPointNode *next_30;
};

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_current_translate(ModelProbeMapPointVec3f *position);
extern void render_matrix_current_rotate_euler(s32 *rotation, s32 repeat_z);
extern void render_matrix_current_scale(ModelProbeMapPointVec3f *scale);
extern s32 render_matrix_push_copy(void *source);
extern s32 render_matrix_invert(void *matrix);
extern void render_matrix_transform_point(s32 matrix, ModelProbeMapPointVec3f *input,
                         ModelProbeMapPointVec3f *output);
extern void render_matrix_pop(void);

s32 model_probe_map_point(ModelProbeMapPointVec3f *output, ModelProbeMapPointVec3f *input,
                ModelProbeMapPointNode *node, s16 *selector) {
    ModelProbeMapPointVec3f transformed;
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
