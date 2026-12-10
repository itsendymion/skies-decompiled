typedef signed int s32;
typedef float f32;

typedef f32 Matrix4x4[4][4];

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern Vec3 rotation_scaled_up_vector;

extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_rotate_yxz(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_direction(void *matrix, const void *source, void *destination);

void rotation_scaled_fixed_vector(Vec3 *destination, const s32 rotation[2], s32 z, f32 scale) {
    Matrix4x4 matrix;

    rotation_scaled_up_vector.y = scale;
    render_matrix_set_identity(matrix);
    render_matrix_rotate_yxz(matrix, rotation[0], rotation[1], z);
    render_matrix_transform_direction(matrix, &rotation_scaled_up_vector, destination);
}
