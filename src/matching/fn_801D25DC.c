typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct Vec3f801D25DC {
    f32 x;
    f32 y;
    f32 z;
} Vec3f801D25DC;

typedef struct Fn801D25DCNode Fn801D25DCNode;

struct Fn801D25DCNode {
    void *value_00;
    s16 field_04;
    s16 selector_06;
    Vec3f801D25DC position_08;
    s32 rotation_14[3];
    Vec3f801D25DC scale_20;
    Fn801D25DCNode *child_2C;
    Fn801D25DCNode *next_30;
};

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_current_translate(Vec3f801D25DC *position);
extern void render_matrix_current_rotate_euler(s32 *rotation, s32 repeat_z);
extern void render_matrix_current_scale(Vec3f801D25DC *scale);
extern void render_matrix_copy_current_out(void *transform);
extern void render_matrix_pop(void);

void model_probe_store_matrices(Fn801D25DCNode *node) {
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_current_translate(&node->position_08);
    render_matrix_current_rotate_euler(node->rotation_14, 0);
    render_matrix_current_scale(&node->scale_20);

    if (node->value_00 != 0) {
        render_matrix_copy_current_out((char *)node->value_00 + 0x18);
    }

    if (node->child_2C != 0) {
        model_probe_store_matrices(node->child_2C);
    }

    render_matrix_pop();

    if (node->next_30 != 0) {
        model_probe_store_matrices(node->next_30);
    }
}
