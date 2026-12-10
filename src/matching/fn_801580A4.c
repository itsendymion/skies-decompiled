typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern const f32 lbl_8034A8F8;
extern const double lbl_8034A928;
extern const f32 lbl_8034A930;
extern u32 angle_undefined_flags[];

extern double __fabs(double value);
extern f32 math_signed_sqrt(double value);
extern double fn_802629B0(f32 y, f32 x);

void direction_to_masked_rotation(s32 rotation[3], const Vec3 *vector) {
    f32 z;
    f32 clamped_z;
    f32 horizontal;
    f32 angle;
    f32 scaled;
    s32 result;

    z = vector->z;
    clamped_z = ((f32)__fabs(z) < lbl_8034A928) ? lbl_8034A8F8 : z;

    horizontal = math_signed_sqrt((vector->x * vector->x) +
                             (clamped_z * clamped_z));
    if (lbl_8034A8F8 != vector->y || lbl_8034A8F8 != horizontal) {
        angle = (f32)fn_802629B0(vector->y, horizontal);
        scaled = lbl_8034A930 * angle;
        result = (s32)scaled;
        result &= 0xFFFF;
        rotation[0] = result;
        angle_undefined_flags[0] = 0;
    } else {
        rotation[0] = 0;
        angle_undefined_flags[0] = 1;
    }

horizontal_angle:
    if (lbl_8034A8F8 != vector->x || lbl_8034A8F8 != clamped_z) {
        angle = (f32)fn_802629B0(vector->x, clamped_z);
        scaled = lbl_8034A930 * angle;
        result = (s32)scaled + 0x8000;
        result &= 0xFFFF;
        rotation[1] = result;
        angle_undefined_flags[1] = 0;
    } else {
        rotation[1] = 0;
        angle_undefined_flags[1] = 1;
    }

clear_third:
    rotation[2] = 0;
}
