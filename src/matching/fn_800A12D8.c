typedef int s32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern f32 math_signed_sqrt(double value);
extern f32 angle_cosine_16bit(s32 angle);
extern f32 angle_sine_16bit(s32 angle);

#pragma fp_contract on
void point_rotate_about_xz(Vec3f *out, Vec3f *base, s32 angle) {
    Vec3f delta = *out;
    Vec3f *delta_view = &delta;

    delta.x -= base->x;
    delta.z -= base->z;

    if (delta.x || delta.z) {
        math_signed_sqrt((delta.x * delta.x) + (delta.z * delta.z));
        {
            f32 sin = angle_sine_16bit(angle);
            f32 cos = angle_cosine_16bit(angle);
            f32 x = delta_view->x;
            f32 z = delta_view->z;

            out->x = (x * cos) - (z * sin);
            out->z = (x * sin) + (z * cos);
            out->x += base->x;
            out->z += base->z;
        }
    }
}
#pragma fp_contract reset
