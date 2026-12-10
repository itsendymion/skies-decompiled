typedef float f32;
typedef signed char s8;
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
extern void render_matrix_set_identity(s32 arg0);
extern void render_matrix_rotate_x(s32 arg0, s32 arg1);
extern void render_matrix_rotate_y(s32 arg0, s32 arg1);
extern void render_matrix_rotate_z(s32 arg0, s32 arg1);
extern void render_matrix_transform_point(s32 arg0, Vec3f *input, Vec3f *output);
extern void render_matrix_pop(void);

void vector_z_rotate_by_mode(Vec3f *value, s8 mode, f32 x, f32 z, f32 y) {
    Vec3f input;
    Vec3f temp;
    Vec3f output;

    input.x = lbl_803488AC;
    input.y = lbl_803488AC;
    input.z = y;

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);

    switch (mode) {
    case 1:
        render_matrix_rotate_z(0, (s32)(lbl_803488C0 * x));
        render_matrix_rotate_y(0, (s32)(lbl_803488C0 * z));
        render_matrix_transform_point(0, &input, &temp);
        break;
    case 0:
        render_matrix_rotate_x(0, (s32)(lbl_803488C0 * x));
        render_matrix_rotate_y(0, (s32)(lbl_803488C0 * z));
        render_matrix_transform_point(0, &input, &temp);
        break;
    case 2:
        render_matrix_rotate_y(0, (s32)(lbl_803488C0 * z));
        render_matrix_transform_point(0, &input, &output);
        render_matrix_rotate_x(0, (s32)(lbl_803488C0 * x));
        render_matrix_transform_point(0, &output, &temp);
        break;
    }

    render_matrix_pop();

    value->x = temp.x;
    value->y = temp.y;
    value->z = temp.z;
}
