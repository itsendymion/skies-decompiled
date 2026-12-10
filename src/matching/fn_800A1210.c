typedef int s32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern f32 angle_cosine_16bit(s32 angle);
extern f32 angle_sine_16bit(s32 angle);

/* Places `out` on a horizontal circle around `base`: angle in degrees,
 * x = cos * scale, z = sin * scale, y = base y. */
void point_on_horizontal_circle(Vec3f *out, Vec3f *base, f32 scale, s32 angle) {
    /* 182.04445 = 65536 / 360: degrees to 16-bit angle units. */
    s32 scaled_angle = (s32)(182.04445f * (f32)angle);

    out->x = scale * angle_cosine_16bit(scaled_angle);
    out->z = scale * angle_sine_16bit(scaled_angle);
    out->x += base->x;
    out->y = base->y;
    out->z += base->z;
}
