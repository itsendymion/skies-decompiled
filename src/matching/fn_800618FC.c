typedef float f32;
typedef int s32;
typedef unsigned int u32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern const f32 lbl_803488C0;
extern const f32 lbl_803488AC;
extern const f32 lbl_803488CC;

extern f32 battle_distance_3d(f32 *arg0, f32 *arg1);
extern void direction_angles_from_a_to_b(void *arg0, Vec3f *arg1, Vec3f *arg2);
extern void vec3_scaled_gap_reduce(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(s32 arg0);
extern void render_matrix_rotate_y(s32 arg0, s32 arg1);
extern void render_matrix_rotate_z(s32 arg0, s32 arg1);
extern void render_matrix_transform_point(s32 arg0, Vec3f *arg1, Vec3f *arg2);
extern void render_matrix_pop(void);

void battle_camera_offset_with_z_and_rotation(Vec3f *output, Vec3f *arg1, Vec3f *arg2,
                 f32 angle_x, f32 angle_z, f32 offset_z) {
    Vec3f input;
    Vec3f result;
    Vec3f transformed;
    Vec3f rotated;
    Vec3f delta;
    Vec3f angles;
    f32 distance;

    distance = battle_distance_3d((f32 *)arg1, (f32 *)arg2);
    distance *= lbl_803488CC;
    distance += offset_z;

    direction_angles_from_a_to_b(&angles, arg1, arg2);

    input.z = distance;
    input.x = lbl_803488AC;
    input.y = lbl_803488AC;

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    render_matrix_rotate_y(0, (s32)(lbl_803488C0 * angle_z));
    render_matrix_transform_point(0, &input, &transformed);
    render_matrix_pop();

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    render_matrix_rotate_z(0, (s32)(lbl_803488C0 * angle_x));
    render_matrix_transform_point(0, &transformed, &rotated);
    render_matrix_pop();

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    render_matrix_rotate_y(0, *(u32 *)&angles.y);
    render_matrix_transform_point(0, &rotated, &result);
    render_matrix_pop();

    vec3_scaled_gap_reduce(arg1, arg2, &delta);
    output->x = result.x + delta.x;
    output->y = result.y + delta.y;
    output->z = result.z + delta.z;
}
