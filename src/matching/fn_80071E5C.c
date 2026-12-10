typedef float f32;

extern f32 math_signed_sqrt(double);

/* Distance between two points in the XZ plane. */
f32 battle_distance_xz(f32 *arg0, f32 *arg1) {
    f32 x = arg1[0] - arg0[0];
    f32 z = arg1[2] - arg0[2];

    return math_signed_sqrt((x * x) + (z * z));
}
