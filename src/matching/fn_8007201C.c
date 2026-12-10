typedef signed int s32;
typedef float f32;
typedef double f64;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Angles {
    s32 x;
    s32 y;
    s32 z;
} Angles;

extern const f32 lbl_80348A1C;
extern const f32 lbl_80348A20;

extern f32 math_signed_sqrt(double value);
extern f64 fn_802629B0(double first, double second);

void direction_to_angles(Angles *angles, Vec3 *vector)
{
    f32 angle;
    f32 scaled;
    s32 result;

    angle = (f32)fn_802629B0(
        vector->y,
        math_signed_sqrt((vector->x * vector->x) + (vector->z * vector->z)));
    scaled = lbl_80348A1C * angle;
    result = (s32)scaled;
    if (result > 0x7FFF) {
        result -= 0x10000;
    } else if (result < -0x8000) {
        result += 0x10000;
    }
    angles->x = result;

    if (lbl_80348A20 == vector->x) {
        angles->y = 0;
        if (vector->z > lbl_80348A20) {
            angles->y = 0x8000;
        }
    } else {
        angle = (f32)fn_802629B0(vector->x, -vector->z);
        scaled = lbl_80348A1C * angle;
        result = (s32)scaled;
        result = -result;
        if (result > 0x7FFF) {
            result -= 0x10000;
        } else if (result < -0x8000) {
            result += 0x10000;
        }
        angles->y = result;
    }

    angles->z = 0;
}
