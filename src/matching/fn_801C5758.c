typedef float f32;
typedef signed int s32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern f32 lbl_8034BBE0;

extern f32 vector_dot_product(Vec3f *arg0, Vec3f *arg1);

/*
 * Returns 0 when the XZ dot product of (arg1 - arg0) with arg2 is positive,
 * otherwise 1 (also 1 for any null pointer).
 */
s32 point_is_behind_direction_xz(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2) {
    s32 result;
    Vec3f delta_xz;
    Vec3f arg2_xz;

    result = 1;
    if (arg2 != 0 && arg0 != 0 && arg1 != 0) {
        delta_xz.x = arg1->x - arg0->x;
        delta_xz.y = lbl_8034BBE0;
        delta_xz.z = arg1->z - arg0->z;
        arg2_xz.x = arg2->x;
        arg2_xz.y = lbl_8034BBE0;
        arg2_xz.z = arg2->z;

        if (vector_dot_product(&delta_xz, &arg2_xz) > lbl_8034BBE0) {
            result = 0;
        }
    }

    return result;
}
