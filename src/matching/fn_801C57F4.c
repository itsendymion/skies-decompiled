typedef float f32;
typedef signed int s32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern f32 lbl_8034BBE0;

extern f32 vector_length(Vec3f *arg0);

/*
 * Returns 1 when the XZ distance between arg0 and arg1 is <= arg2 (also 1
 * for a null pointer). The inner block is the inlined points_distance_xz.
 */
s32 points_within_xz_distance(Vec3f *arg0, Vec3f *arg1, f32 arg2) {
    s32 result;
    f32 distance;
    Vec3f delta_xz;

    result = 1;
    if (arg0 != 0 && arg1 != 0) {
        distance = lbl_8034BBE0;
        if (arg0 != 0 && arg1 != 0) {
            delta_xz.x = arg0->x - arg1->x;
            delta_xz.y = distance;
            delta_xz.z = arg0->z - arg1->z;
            distance = vector_length(&delta_xz);
        }

        result = distance <= arg2;
    }

    return result;
}
