typedef float f32;

typedef f32 Matrix4x4[4][4];

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_rotate_y(void *matrix, const void *transform);
extern void render_matrix_transform_direction(void *matrix, const void *source, void *destination);

void matrix_transform_point(Vec3 *destination, const Vec3 *source,
                 const void *transform) {
    Matrix4x4 matrix;

    render_matrix_set_identity(matrix);
    render_matrix_rotate_y(matrix, transform);
    if (destination != source) {
        render_matrix_transform_direction(matrix, source, destination);
    } else {
        Vec3 copy;

        copy.x = source->x;
        copy.y = source->y;
        copy.z = source->z;
        render_matrix_transform_direction(matrix, &copy, destination);
    }
}
