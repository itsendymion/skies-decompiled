typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern const f32 lbl_8034BEEC;
extern const f32 lbl_8034BEF0;
extern u8 angle_undefined_flags[];

extern f32 math_signed_sqrt(double value);
extern double fn_802629B0(double x, double z);

void angle_pitch_and_yaw_of_vector(s32 rotation[3], const Vec3 *vector) {
    f32 horizontal;
    f32 angle;
    f32 scaled;
    s32 result;

    horizontal =
        math_signed_sqrt(vector->x * vector->x + vector->z * vector->z);
    if (lbl_8034BEEC == vector->y && lbl_8034BEEC == horizontal) {
        goto zero_vertical;
    }

    angle = (f32)fn_802629B0(vector->y, horizontal);
    scaled = lbl_8034BEF0 * angle;
    result = (s32)scaled;
    result &= 0xFFFF;
    rotation[0] = result;
    *(unsigned int *)(angle_undefined_flags + 0) = 0;
    goto horizontal_angle;

zero_vertical:
    rotation[0] = 0;
    *(unsigned int *)(angle_undefined_flags + 0) = 1;

horizontal_angle:
    if (lbl_8034BEEC == vector->x && lbl_8034BEEC == vector->z) {
        goto zero_horizontal;
    }

    angle = (f32)fn_802629B0(vector->x, vector->z);
    scaled = lbl_8034BEF0 * angle;
    result = (s32)scaled + 0x8000;
    result &= 0xFFFF;
    rotation[1] = result;
    *(unsigned int *)(angle_undefined_flags + 4) = 0;
    goto clear_third;

zero_horizontal:
    rotation[1] = 0;
    *(unsigned int *)(angle_undefined_flags + 4) = 1;

clear_third:
    rotation[2] = 0;
}
