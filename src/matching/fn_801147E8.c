typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern const f32 lbl_80349DF4;
extern const f32 lbl_80349DF8;

extern s32 direction_roll_of_vector(const Vec3 *source, const Vec3 *direction);
extern void angle_pitch_and_yaw_of_vector(s32 rotation[3], const Vec3 *direction);
extern void rotation_scaled_fixed_vector(Vec3 *destination, const s32 rotation[2], s32 z,
                        f32 scale);
extern s32 actor_push_out_walls(u8 *object, s32 angle, const s32 rotation[3]);
extern s32 actor_seat_on_ground_three_point(u8 *object, s32 angle, const s32 rotation[3]);

#pragma fp_contract on
s32 actor_surface_move(u8 *object, s32 angle_offset, f32 scale)
{
    s32 rotation[3];
    s32 angle;
    s32 result;

    angle = direction_roll_of_vector((Vec3 *)(object + 0xCC),
                        (Vec3 *)(object + 0xD8));
    angle += angle_offset;
    angle_pitch_and_yaw_of_vector(rotation, (Vec3 *)(object + 0xD8));
    rotation_scaled_fixed_vector((Vec3 *)(object + 0xCC), rotation, angle, lbl_80349DF4);

    if (lbl_80349DF8 != scale) {
        ((Vec3 *)(object + 0x38))->x +=
            ((Vec3 *)(object + 0xCC))->x * scale;
        ((Vec3 *)(object + 0x38))->y +=
            ((Vec3 *)(object + 0xCC))->y * scale;
        ((Vec3 *)(object + 0x38))->z +=
            ((Vec3 *)(object + 0xCC))->z * scale;
    }

    result = actor_seat_on_ground_three_point(object, angle, rotation);
    angle = direction_roll_of_vector((Vec3 *)(object + 0xCC),
                        (Vec3 *)(object + 0xD8));
    angle_pitch_and_yaw_of_vector(rotation, (Vec3 *)(object + 0xD8));
    rotation_scaled_fixed_vector((Vec3 *)(object + 0xCC), rotation, angle, lbl_80349DF4);

    if (actor_push_out_walls(object, angle, rotation) != 0) {
        result = actor_seat_on_ground_three_point(object, angle, rotation);
        angle = direction_roll_of_vector((Vec3 *)(object + 0xCC),
                            (Vec3 *)(object + 0xD8));
        angle_pitch_and_yaw_of_vector(rotation, (Vec3 *)(object + 0xD8));
        rotation_scaled_fixed_vector((Vec3 *)(object + 0xCC), rotation, angle,
                    lbl_80349DF4);
    }

    return result;
}
#pragma fp_contract reset
