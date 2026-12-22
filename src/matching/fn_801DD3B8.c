typedef signed int s32;
typedef float f32;

typedef f32 Matrix4x4[4][4];

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern const Vec3 rotation_turn_axis;
extern const Vec3 rotation_turn_up_axis;

extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_rotate_yxz(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_direction(void *matrix, const void *source, void *destination);

void rotation_turn_fixed_pair_reversed(Vec3 *destination_a, Vec3 *destination_b,
                 const s32 rotation[3]) {
    Matrix4x4 matrix;

    render_matrix_set_identity(matrix);
    render_matrix_rotate_yxz(matrix, rotation[0], rotation[1], rotation[2]);
    render_matrix_transform_direction(matrix, &rotation_turn_axis, destination_a);
    render_matrix_transform_direction(matrix, &rotation_turn_up_axis, destination_b);
    destination_a->x = -destination_a->x;
    destination_a->y = -destination_a->y;
    destination_a->z = -destination_a->z;
}
