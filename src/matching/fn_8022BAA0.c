typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern void angle_pitch_and_yaw_of_vector(s32 *transform, const Vec3 *delta);
extern s32 direction_roll_of_vector(const Vec3 *output, const Vec3 *delta);

s32 camera_rotation_from_basis(s32 *transform, const Vec3 *position,
                const Vec3 *basis, const Vec3 *output) {
    Vec3 delta;
    s32 result;

    delta.x = position->x - basis->x;
    delta.y = position->y - basis->y;
    delta.z = position->z - basis->z;
    angle_pitch_and_yaw_of_vector(transform, &delta);

    if (transform[0] < 0) {
        transform[0] = 0;
    }
    if (transform[1] < 0) {
        transform[1] = 0;
    }

    result = direction_roll_of_vector(output, &delta);
    return (0 <= result) ? ((-result) & 0xFFFF) : 0;
}
