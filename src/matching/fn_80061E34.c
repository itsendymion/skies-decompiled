typedef float f32;
typedef int s32;
typedef unsigned int u32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern const f32 lbl_803488AC;
extern const f32 lbl_803488C0;

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(int arg0);
extern void render_matrix_rotate_y(int arg0, s32 arg1);
extern void render_matrix_transform_point(int arg0, Vec3f *arg1, Vec3f *arg2);
extern void render_matrix_pop(void);
extern void render_matrix_rotate_zyx(int arg0, u32 arg1, u32 arg2, u32 arg3);

void vector_yz_rotate_then_apply_rotation(Vec3f *output, u32 *rotation, f32 angle, f32 z, f32 y) {
    Vec3f input;
    Vec3f transformed;

    input.x = lbl_803488AC;
    input.y = y;
    input.z = z;

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    render_matrix_rotate_y(0, (s32)(lbl_803488C0 * angle));
    render_matrix_transform_point(0, &input, &transformed);
    render_matrix_pop();

    input.x = transformed.x;
    input.y = transformed.y;
    input.z = transformed.z;

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    render_matrix_rotate_zyx(0, rotation[0], rotation[1], rotation[2]);
    render_matrix_transform_point(0, &input, &transformed);
    render_matrix_pop();

    output->x = transformed.x;
    output->y = transformed.y;
    output->z = transformed.z;
}
