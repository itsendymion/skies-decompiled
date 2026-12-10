typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef f32 Matrix4x4[4][4];

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern const f32 lbl_8034BEEC;
extern const f32 lbl_8034BEF0;
extern u8 angle_undefined_flags[];

extern void angle_pitch_and_yaw_of_vector(s32 rotation[3], const Vec3 *direction);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_rotate_x(void *matrix, s32 angle);
extern void render_matrix_rotate_y(void *matrix, s32 angle);
extern void render_matrix_transform_direction(void *matrix, const void *source, void *destination);
extern double fn_802629B0(f32 x, f32 z);

void rotation_against_direction_with_roll(s32 rotation[3], const Vec3 *direction,
                 const Vec3 *source) {
    Vec3 reversed;
    Matrix4x4 matrix;
    Vec3 transformed;
    f32 angle;
    f32 scaled;
    s32 result;

    reversed.x = -direction->x;
    reversed.y = -direction->y;
    reversed.z = -direction->z;
    angle_pitch_and_yaw_of_vector(rotation, &reversed);
    render_matrix_set_identity(matrix);
    render_matrix_rotate_x(matrix, -rotation[0]);
    render_matrix_rotate_y(matrix, -rotation[1]);
    render_matrix_transform_direction(matrix, source, &transformed);

    if (lbl_8034BEEC == transformed.x &&
        lbl_8034BEEC == transformed.y) {
        goto zero_angle;
    }

    angle = (f32)fn_802629B0(transformed.x, transformed.y);
    scaled = lbl_8034BEF0 * angle;
    *(unsigned int *)(angle_undefined_flags + 8) = 0;
    result = -(s32)scaled;
    result &= 0xFFFF;
    goto store_angle;

zero_angle:
    *(unsigned int *)(angle_undefined_flags + 8) = 1;
    result = 0;

store_angle:
    rotation[2] = result;
}
