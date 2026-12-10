typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern s32 direction_roll_of_vector(const Vec3 *source, const Vec3 *direction);

s32 camera_negated_angle_between(const Vec3 *direction, const Vec3 *source) {
    s32 result = direction_roll_of_vector(source, direction);

    if (0 <= result) {
        return (-result) & 0xFFFF;
    }
    return 0;
}
