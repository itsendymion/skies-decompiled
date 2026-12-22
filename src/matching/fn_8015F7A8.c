typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Rotation3 {
    s32 x;
    s32 y;
    s32 z;
} Rotation3;

typedef struct VectorZero3 {
    f32 x;
    f32 y;
    f32 z;
    f32 zero;
} VectorZero3;

extern Vec3 rotation_angles_axis_a;
extern Vec3 rotation_angles_axis_b;
extern f32 lbl_8034AA80;
extern f32 lbl_8034AA84;

extern void render_matrix_copy(void *out, void *matrix);
extern void render_matrix_copy_current_out(void *matrix);
extern void render_matrix_clear_translation(void *matrix);
extern void render_matrix_transform_direction(void *matrix, Vec3 *in, Vec3 *out);
extern f32 math_signed_sqrt(f32 value);
extern double fn_802629B0(f32 y, f32 x);
extern void vector_rotate_by_angles(Vec3 *in, Vec3 *out, s32 x, s32 y, s32 z);

#pragma fp_contract on
void matrix_to_rotation_angles(void *matrix_in, Rotation3 *out)
{
    Vec3 axis_a = rotation_angles_axis_a;
    Vec3 axis_b = rotation_angles_axis_b;
    Vec3 tmp;
    Vec3 vec_a;
    Vec3 vec_b;
    u8 matrix[0x44];
    f32 x;
    f32 y;
    f32 z;
    f32 length;

    if (matrix_in != 0) {
        render_matrix_copy(matrix, matrix_in);
    } else {
        render_matrix_copy_current_out(matrix);
    }

    render_matrix_clear_translation(matrix);
    render_matrix_transform_direction(matrix, &axis_a, &vec_a);
    render_matrix_transform_direction(matrix, &axis_b, &vec_b);

    y = vec_a.y;
    x = vec_a.x;
    z = vec_a.z;
    length = math_signed_sqrt((x * x) + (y * y));

    if (lbl_8034AA80 == x && lbl_8034AA80 == y) {
        out->z = 0;
    } else {
        out->z = -(s32)(lbl_8034AA84 * (f32)fn_802629B0(y, x));
    }

    vector_rotate_by_angles(&vec_a, &tmp, 0, 0, out->z);
    vec_a.x = tmp.x;
    vec_a.y = tmp.y;
    vec_a.z = tmp.z;
    vector_rotate_by_angles(&vec_b, &tmp, 0, 0, out->z);
    {
        VectorZero3 copy;
        copy.x = tmp.x;
        copy.y = tmp.y;
        copy.z = tmp.z;
        copy.zero = 0.0f;
        vec_b.x = copy.x;
        vec_b.y = copy.y;
        vec_b.z = copy.z;

        if (copy.zero == z && copy.zero == length) {
            out->y = 0;
        } else {
            out->y = (s32)(lbl_8034AA84 * (f32)fn_802629B0(z, length));
        }
    }

    vector_rotate_by_angles(&vec_a, &tmp, 0, out->y, 0);
    vec_a.x = tmp.x;
    vec_a.y = tmp.y;
    vec_a.z = tmp.z;
    vector_rotate_by_angles(&vec_b, &tmp, 0, out->y, 0);
    {
        VectorZero3 copy;
        copy.x = tmp.x;
        copy.y = tmp.y;
        copy.z = tmp.z;
        copy.zero = 0.0f;
        vec_b.x = copy.x;
        vec_b.y = copy.y;
        vec_b.z = copy.z;

        if (copy.zero == vec_b.y && copy.zero == vec_b.z) {
            out->x = 0;
        } else {
            out->x = (s32)(lbl_8034AA84 *
                    (f32)fn_802629B0(vec_b.y, vec_b.z));
        }
    }

    vector_rotate_by_angles(&vec_a, &tmp, out->x, 0, 0);
    vec_a.x = tmp.x;
    vec_a.y = tmp.y;
    vec_a.z = tmp.z;
    vector_rotate_by_angles(&vec_b, &tmp, out->x, 0, 0);
    vec_b.x = tmp.x;
    vec_b.y = tmp.y;
    vec_b.z = tmp.z;

    out->x *= -1;
    out->y *= -1;
    out->z *= -1;
}
#pragma fp_contract reset
