typedef float f32;
typedef int s32;
typedef unsigned int u32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern const f32 lbl_803488C0;
extern const f32 lbl_803488CC;
extern const f32 lbl_803488D0;
extern void render_matrix_rotate_z(s32, s32);
extern void render_matrix_rotate_x(s32, s32);

extern f32 battle_distance_3d(f32 *arg0, f32 *arg1);
extern void direction_angles_from_a_to_b(void *arg0, Vec3f *arg1, Vec3f *arg2);
extern void vec3_scaled_gap_reduce(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(s32 arg0);
extern void render_matrix_rotate_y(s32 arg0, s32 arg1);
extern void render_matrix_transform_point(s32 arg0, Vec3f *arg1, Vec3f *arg2);
extern void render_matrix_pop(void);

void battle_camera_offset_from_two_points(Vec3f *output, Vec3f *arg1, Vec3f *arg2,
                 f32 angle_x, f32 angle_z) {
    Vec3f input;
    Vec3f result;
    Vec3f transformed;
    Vec3f delta;
    Vec3f angles;
    f32 distance;
    f32 scaled_distance;

    distance = battle_distance_3d((f32 *)arg1, (f32 *)arg2);
    scaled_distance = distance * lbl_803488CC;

    input.x = 0.0f;
    input.y = 0.0f;
    if (arg1->z > arg2->z) {
        input.z = scaled_distance;
        direction_angles_from_a_to_b(&angles, arg1, arg2);
    } else {
        input.z = -scaled_distance;
        direction_angles_from_a_to_b(&angles, arg2, arg1);
    }

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    render_matrix_rotate_y(0, (s32)(lbl_803488C0 * angle_z));
    render_matrix_rotate_z(0, (s32)(lbl_803488C0 * angle_x));
    render_matrix_transform_point(0, &input, &transformed);
    render_matrix_pop();


    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    render_matrix_rotate_x(0, *(u32 *)&angles.x);
    render_matrix_rotate_y(0, *(u32 *)&angles.y);
    render_matrix_transform_point(0, &transformed, &result);
    render_matrix_pop();

    vec3_scaled_gap_reduce(arg1, arg2, &delta);
    if (output->y < 0.0f) output->y *= lbl_803488D0;
    output->x = result.x + delta.x;
    output->y = result.y + delta.y;
    output->z = result.z + delta.z;
}
