#pragma fp_contract on

typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;


extern const f32 lbl_8034C380;

extern f32 math_signed_sqrt(double value);
extern double fn_802629B0(double y, double x);

void points_to_rotation(Vec3 *from, Vec3 *to, s32 rotation[3]) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 horizontal;
    f32 total;
    f32 angle;
    f32 scaled;
    s32 result;

    if (from != 0 && to != 0 && rotation != 0) {
        dx = to->x - from->x;
        dz = to->z - from->z;
        dy = to->y - from->y;
        horizontal = (f32)(dx * dx) + (f32)(dz * dz);
        total = horizontal + dy * dy;
        if (0.0f == total) {
            rotation[1] = 0;
            rotation[0] = 0;
            goto clear_third;
        }

        horizontal = math_signed_sqrt(horizontal);
        angle = (f32)fn_802629B0(-dy, horizontal);
        scaled = lbl_8034C380 * angle;
        result = (s32)scaled;
        rotation[0] = result;

        if (0.0f == dx && 0.0f == dz) {
            rotation[1] = 0;
            goto clear_third;
        }

        angle = (f32)fn_802629B0(dx, dz);
        scaled = lbl_8034C380 * angle;
        result = (s32)scaled;
        rotation[1] = result;

clear_third:
        rotation[2] = 0;
    }
}
