typedef int s32;
typedef float Matrix4x4[4][4];

extern void render_matrix_set_identity(Matrix4x4 matrix);
extern void render_matrix_rotate_zyx(Matrix4x4 matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(Matrix4x4 matrix, const void *input, void *output);

void vector_rotate_by_angles(const void *input, void *output, s32 x, s32 y, s32 z)
{
    Matrix4x4 matrix;

    if (input != 0 && output != 0) {
        render_matrix_set_identity(matrix);
        render_matrix_rotate_zyx(matrix, x, y, z);
        render_matrix_transform_point(matrix, input, output);
    }
}
