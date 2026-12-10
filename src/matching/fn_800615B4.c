typedef float f32;
typedef unsigned int u32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(int arg0);
extern void render_matrix_rotate_zyx(int arg0, u32 arg1, u32 arg2, u32 arg3);
extern void render_matrix_transform_point(int arg0, Vec3f *arg1, Vec3f *arg2);
extern void render_matrix_pop(void);

/*
 * Rotate a point by the integer-degree angles arg2[0..2]: identity,
 * then Z, Y and X rotations (render_matrix_rotate_zyx), then multiply.
 */
void battle_point_rotate_degrees(Vec3f *arg0, Vec3f *arg1, u32 *arg2) {
    Vec3f input;
    Vec3f output;

    input.x = arg0->x;
    input.y = arg0->y;
    input.z = arg0->z;

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    render_matrix_rotate_zyx(0, arg2[0], arg2[1], arg2[2]);
    render_matrix_transform_point(0, &input, &output);
    render_matrix_pop();

    arg1->x = output.x;
    arg1->y = output.y;
    arg1->z = output.z;
}
