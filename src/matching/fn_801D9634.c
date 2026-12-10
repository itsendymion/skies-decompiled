typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern const f32 lbl_8034BE68;
extern const f32 lbl_8034BE6C;

extern f32 math_signed_sqrt(double value);
extern double fn_802629B0(double y, double x);

void scene_light_direction_angles(Vec3 *vector, s32 rotation[3]) {
    f32 horizontal;
    f32 total;
    f32 angle;
    f32 scaled;
    s32 result;

    horizontal = vector->x * vector->x + vector->z * vector->z;
    total = horizontal + vector->y * vector->y;
    if (lbl_8034BE68 == total) {
        rotation[0] = 0;
        rotation[1] = 0;
        goto clear_third;
    }

    horizontal = math_signed_sqrt(horizontal);
    angle = (f32)fn_802629B0(-vector->y, horizontal);
    scaled = lbl_8034BE6C * angle;
    result = (s32)scaled;
    rotation[0] = result;

    if (lbl_8034BE68 == vector->x && lbl_8034BE68 == vector->z) {
        rotation[1] = 0;
        goto clear_third;
    }

    angle = (f32)fn_802629B0(vector->x, vector->z);
    scaled = lbl_8034BE6C * angle;
    result = (s32)scaled;
    rotation[1] = result;

clear_third:
    rotation[2] = 0;
}
