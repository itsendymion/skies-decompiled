typedef signed int s32;
typedef float f32;

typedef f32 Matrix4x4[4][4];

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern const f32 lbl_8034BEEC;

extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_rotate_yxz(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_direction(void *matrix, const void *source, void *destination);

void rotation_length_vector(Vec3 *destination, const s32 rotation[3], f32 scale) {
    Vec3 direction;
    Matrix4x4 matrix;

    direction.y = lbl_8034BEEC;
    direction.x = lbl_8034BEEC;
    direction.z = -scale;
    render_matrix_set_identity(matrix);
    render_matrix_rotate_yxz(matrix, rotation[0], rotation[1], rotation[2]);
    render_matrix_transform_direction(matrix, &direction, destination);
}
