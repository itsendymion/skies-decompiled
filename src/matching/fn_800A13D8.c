typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef f32 Matrix4x4[4][4];
typedef struct Vec6 {
    f32 value[6];
} Vec6;

extern const f32 lbl_80348D70;
extern const double lbl_80348DC0;
extern const f32 lbl_80348DC8;
extern const f32 actor_pose_constants[];
extern const f32 rotation_yxz_basis[];
extern f32 rotation_yxz_axes[6];
extern f32 *rotation_yxz_second_axis;
extern f32 *rotation_yxz_first_axis;
extern double __fabs(double value);

extern void block_copy_bytes(void *destination, const void *source, u32 size);
extern void render_matrix_copy_current_out(void *matrix);
extern void render_matrix_clear_translation(void *matrix);
extern void render_matrix_transform_directions();
extern f32 math_signed_sqrt(double value);
extern double fn_802629B0(double y, double x);
extern void render_matrix_rotate_y(void *matrix, s32 angle);
extern void render_matrix_rotate_x(void *matrix, s32 angle);
extern void render_matrix_transform_points();

#pragma fp_contract on
void matrix_rotation_angles_yxz(void *matrix, s32 rotation[3])
{
    f32 transformed[6];
    Matrix4x4 state;
    Matrix4x4 scratch;
    f32 x;
    f32 y;
    f32 z;
    f32 horizontal;
    f32 angle;
    f32 scaled;
    s32 result;

    if (matrix != 0) {
        block_copy_bytes(state, matrix, 0x40);
    } else {
        render_matrix_copy_current_out(state);
    }
    render_matrix_clear_translation(state);
    render_matrix_transform_directions(state, rotation_yxz_basis, rotation_yxz_axes, 2);

    x = rotation_yxz_second_axis[0];
    if (__fabs(x) < lbl_80348DC0) {
        x = lbl_80348D70;
    }
    y = rotation_yxz_second_axis[1];
    if (__fabs(y) < lbl_80348DC0) {
        y = lbl_80348D70;
    }
    z = rotation_yxz_second_axis[2];
    if (__fabs(z) < lbl_80348DC0) {
        z = lbl_80348D70;
    }

    horizontal = math_signed_sqrt(x * x + z * z);
    if (x == lbl_80348D70 && z == lbl_80348D70) {
        rotation[1] = 0;
    } else {
        scaled = (f32)fn_802629B0(x, z);
        scaled = lbl_80348DC8 * scaled;
        result = -(s32)scaled;
        rotation[1] = result;
    }

    block_copy_bytes(scratch, actor_pose_constants, 0x40);
    render_matrix_rotate_y(scratch, rotation[1]);
    render_matrix_transform_points(scratch, rotation_yxz_axes, transformed, 2);
    *(Vec6 *)rotation_yxz_axes = *(Vec6 *)transformed;

    scaled = (f32)fn_802629B0(y, horizontal);
    scaled = lbl_80348DC8 * scaled;
    rotation[0] = (s32)scaled;

    block_copy_bytes(scratch, actor_pose_constants, 0x40);
    render_matrix_rotate_x(scratch, rotation[0]);
    render_matrix_transform_points(scratch, rotation_yxz_axes, transformed, 2);
    *(Vec6 *)rotation_yxz_axes = *(Vec6 *)transformed;

    angle = (f32)fn_802629B0(rotation_yxz_first_axis[0], rotation_yxz_first_axis[1]);
    scaled = lbl_80348DC8 * angle;
    rotation[2] = (s32)scaled;

    rotation[0] *= -1;
    rotation[1] *= -1;
    rotation[2] *= -1;
}
