typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern s32 rotation_roll_of_vector(const Vec3 *source, const s32 rotation[3]);

s32 camera_negated_turn_angle(const s32 rotation[3], const Vec3 *source) {
    s32 result = rotation_roll_of_vector(source, rotation);

    if (0 <= result) {
        return (-result) & 0xFFFF;
    }
    return 0;
}
