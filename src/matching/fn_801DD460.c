typedef signed int s32;

typedef struct Matrix4x4 {
    float values[4][4];
} Matrix4x4;

extern const float rotation_fixed_vector[3];

extern void render_matrix_set_identity(void* matrix);
extern void render_matrix_rotate_yxz(void* matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_direction(void* matrix, const void* source, void* destination);

void rotation_turn_fixed_vector(void* destination, const s32* rotation)
{
    Matrix4x4 matrix;

    render_matrix_set_identity(&matrix);
    render_matrix_rotate_yxz(&matrix, rotation[0], rotation[1], rotation[2]);
    render_matrix_transform_direction(&matrix, rotation_fixed_vector, destination);
}
