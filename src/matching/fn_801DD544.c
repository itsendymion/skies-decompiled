typedef unsigned short u16;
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

int angle_pitch_of_vector(const Vec3 *vector) {
    f32 horizontal;
    f32 angle;
    f32 scaled;

    horizontal =
        math_signed_sqrt(vector->x * vector->x + vector->z * vector->z);
    if (lbl_8034BEEC == vector->y && lbl_8034BEEC == horizontal) {
        goto zero_angle;
    }

    angle = (f32)fn_802629B0(vector->y, horizontal);
    scaled = lbl_8034BEF0 * angle;
    *(unsigned int *)(angle_undefined_flags + 0) = 0;
    return (u16)(int)scaled;

zero_angle:
    *(unsigned int *)(angle_undefined_flags + 0) = 1;
    return 0;
}
