typedef float f32;
typedef int s32;

extern f32 angle_sine_16bit(s32);
extern f32 angle_cosine_16bit(s32);

/* Rotates `out` about `base` in the X/Z plane by a 16-bit angle; y is
 * unchanged (same operation as point_rotate_about_xz). */
void rotate_point_xz_about(f32 *out, f32 *base, s32 angle) {
    f32 x = out[0] - base[0];
    f32 z = out[2] - base[2];
    f32 zero = 0.0f;

    if (x == zero && z == zero) {
        return;
    }

    {
        f32 sin = angle_sine_16bit(angle);
        f32 cos = angle_cosine_16bit(angle);

        out[0] = x * cos - z * sin;
        out[2] = x * sin + z * cos;
        out[0] += base[0];
        out[2] += base[2];
    }
}
