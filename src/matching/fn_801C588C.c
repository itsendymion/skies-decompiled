typedef float f32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern void scene_light_direction_angles(Vec3f *arg0, Vec3f *arg1);
extern void render_matrix_set_identity(void *arg0);
extern void render_matrix_rotate_zyx(void *arg0, u32 arg1, u32 arg2, u32 arg3);
extern void render_matrix_transform_point(void *arg0, Vec3f *arg1, Vec3f *arg2);

/*
 * Converts the 3-D direction from arg0 to arg1 into rotation words in arg2
 * (scene_light_direction_angles). No-op if any pointer is null.
 */
void record_rotation_between_points(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2) {
    Vec3f delta;

    if (arg0 != 0 && arg1 != 0 && arg2 != 0) {
        delta.x = arg1->x - arg0->x;
        delta.y = arg1->y - arg0->y;
        delta.z = arg1->z - arg0->z;
        scene_light_direction_angles(&delta, arg2);
    }
}

/* Rotates a copy of arg0 by the three angle words and writes it to arg1. */
void record_rotate_point_by_angles(Vec3f *arg0, Vec3f *arg1, u32 arg2, u32 arg3, u32 arg4) {
    u8 matrix[0x3C];
    Vec3f input;

    if (arg0 != 0 && arg1 != 0) {
        render_matrix_set_identity(matrix);
        render_matrix_rotate_zyx(matrix, arg2, arg3, arg4);

        if (matrix != 0 && arg0 != 0 && arg1 != 0) {
            input.x = arg0->x;
            input.y = arg0->y;
            input.z = arg0->z;
            render_matrix_transform_point(matrix, &input, arg1);
        }
    }
}
