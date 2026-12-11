typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct PlayerCarriedMoveByStickObject {
    u8 pad_000[0x38];
    f32 field_038;
    f32 field_03C;
    f32 field_040;
    s32 rotation_044[3];
    u8 pad_050[0x7C];
    Vec3 direction_0CC;
    Vec3 source_0D8;
    u8 pad_0E4[0x20];
    f32 saved_104;
    f32 saved_108;
    f32 saved_10C;
} PlayerCarriedMoveByStickObject;

extern const f32 lbl_80349D44;
extern const f32 lbl_80349D58;
extern const f32 lbl_80349D80;
extern const f32 lbl_80349D84;
extern const f32 lbl_80349D88;
extern const f32 lbl_80349D8C;
extern f32 player_stick_speed_scale;

extern f32 controller_stick_magnitude(s32 index, s32 threshold);
extern f32 controller_stick_degrees(s32 index, s32 threshold);
extern s32 angle_difference_wrapped(s32 angle, s32 offset);
extern s32 actor_surface_move(u8 *object, s32 angle_offset, f32 scale);
extern void rotation_against_direction_with_roll(s32 rotation[3], const Vec3 *direction,
                        const Vec3 *source);

#pragma fp_contract on
f32 player_carried_move_by_stick(PlayerCarriedMoveByStickObject *object)
{
    f32 scale;
    f32 magnitude_float;
    f32 direction_float;
    f32 direction_scale;
    s32 angle;
    s32 magnitude;

    object->saved_104 = object->field_038;
    object->saved_108 = object->field_03C;
    object->saved_10C = object->field_040;

    magnitude_float = controller_stick_magnitude(0, 10);
    magnitude_float *= lbl_80349D80;
    scale = magnitude_float * player_stick_speed_scale;

    if (lbl_80349D44 != scale) {
        direction_float = lbl_80349D58 * controller_stick_degrees(0, 10);
        angle = angle_difference_wrapped(0, (s32)direction_float);
        direction_scale = lbl_80349D88;
        magnitude = angle;
        if (magnitude < 0) {
            magnitude = -magnitude;
        }
        scale *= direction_scale *
                 ((f32)(0x8000 - magnitude) / lbl_80349D8C) +
                 lbl_80349D84;
        if (actor_surface_move((u8 *)object, angle / 32, scale) == 0) {
            object->field_038 = object->saved_104;
            object->field_03C = object->saved_108;
            object->field_040 = object->saved_10C;
        }
        object->saved_104 = object->field_038;
        object->saved_108 = object->field_03C;
        object->saved_10C = object->field_040;
        rotation_against_direction_with_roll(object->rotation_044, &object->direction_0CC,
                    &object->source_0D8);
    }
    return scale;
}
#pragma fp_contract reset
