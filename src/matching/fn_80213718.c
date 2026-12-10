typedef int s32;
typedef float f32;
typedef float Matrix4x4[4][4];

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern Vec3f point_back_offset_vector;

extern void render_matrix_set_identity(Matrix4x4 matrix);
extern void render_matrix_rotate_zyx(Matrix4x4 matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(Matrix4x4 matrix, const void *input, void *output);

static inline void ApplyRotation(const void *input, void *output,
                                 s32 x, s32 y, s32 z)
{
    Matrix4x4 matrix;

    if (input != 0 && output != 0) {
        render_matrix_set_identity(matrix);
        render_matrix_rotate_zyx(matrix, x, y, z);
        render_matrix_transform_point(matrix, input, output);
    }
}

void point_back_along_rotation(const Vec3f *input, const s32 *rotation, Vec3f *output,
                 f32 z)
{
    Vec3f rotated;

    if (rotation != 0) {
        point_back_offset_vector.z = z;
        ApplyRotation(&point_back_offset_vector, &rotated, rotation[0], rotation[1],
                      rotation[2]);
        output->x = input->x - rotated.x;
        output->y = input->y - rotated.y;
        output->z = input->z - rotated.z;
    }
}
