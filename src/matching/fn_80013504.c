typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern const f32 lbl_803481B8;
extern void vector_z_rotate_by_mode(Vec3f *value, int mode, f32 x, f32 z, f32 y);
extern void direction_angles_from_a_to_b(void *context, Vec3f *previous, Vec3f *current);

void battle_camera_vector_step_and_forward(Vec3f *current, Vec3f *delta, void *context, f32 y,
                 f32 z) {
    vector_z_rotate_by_mode(current, 0, lbl_803481B8, z, y);

    current->x += delta->x;
    current->z += delta->z;
    current->y = y;

    direction_angles_from_a_to_b(context, delta, current);
}
