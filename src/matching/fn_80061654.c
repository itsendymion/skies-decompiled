typedef float f32;
typedef int s32;
typedef unsigned int u32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern const f32 lbl_803488C0;

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(s32 arg0);
extern void render_matrix_rotate_zyx(s32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void render_matrix_transform_point(s32 arg0, Vec3f *arg1, Vec3f *arg2);
extern void render_matrix_pop(void);
extern void battle_vector_copy(Vec3f *src, Vec3f *dst);
extern void battle_object_rotate_about_pivot(Vec3f *arg0, Vec3f *arg1, void *arg2);

void point_rotate_about_pivot_by_angles(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2, Vec3f *arg3, void *arg4) {
    Vec3f delta;
    Vec3f output;
    Vec3f input;
    f32 dz;
    f32 dy;
    f32 dx;
    s32 angle_x;
    s32 angle_y;
    s32 angle_z;

    dx = arg0->x - arg1->x;
    delta.x = dx;
    dy = arg0->y - arg1->y;
    delta.y = dy;
    dz = arg0->z - arg1->z;
    delta.z = dz;

    angle_x = (s32)(lbl_803488C0 * arg2->x);
    angle_y = (s32)(lbl_803488C0 * arg2->y);
    angle_z = (s32)(lbl_803488C0 * arg2->z);

    input.x = dx;
    input.y = dy;
    input.z = dz;

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    render_matrix_rotate_zyx(0, angle_x, angle_y, angle_z);
    render_matrix_transform_point(0, &input, &output);
    render_matrix_pop();

    arg3->x = output.x;
    arg3->y = output.y;
    arg3->z = output.z;

    arg3->x += arg1->x;
    arg3->y += arg1->y;
    arg3->z += arg1->z;

    if (arg4 != 0) {
        battle_vector_copy(arg3, &delta);
        battle_object_rotate_about_pivot(&delta, arg3, arg4);
    }
}
