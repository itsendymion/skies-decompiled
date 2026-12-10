typedef float f32;

extern f32 math_signed_sqrt(double value);

/* Distance between two points (same as battle_distance_3d). */
f32 camera_points_distance(f32 *arg1, f32 *arg0) {
    f32 x = arg1[0] - arg0[0];
    f32 y = arg1[1] - arg0[1];
    f32 z = arg1[2] - arg0[2];

    return math_signed_sqrt((x * x) + (y * y) + (z * z));
}
