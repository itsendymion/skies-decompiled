typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct BattleCameraChooseOrbitSpeedVec3 {
    f32 x;
    f32 y;
    f32 z;
} BattleCameraChooseOrbitSpeedVec3;

typedef struct BattleCameraChooseOrbitSpeedData {
    s8 id_00;
} BattleCameraChooseOrbitSpeedData;

typedef struct BattleCameraChooseOrbitSpeedMiddle {
    u8 pad_00[0x1C];
    BattleCameraChooseOrbitSpeedVec3 position_1C;
    u8 pad_28[0x24];
    BattleCameraChooseOrbitSpeedData *data_4C;
} BattleCameraChooseOrbitSpeedMiddle;

typedef struct BattleCameraChooseOrbitSpeedOwner {
    u8 pad_00[0x24];
    BattleCameraChooseOrbitSpeedMiddle *middle_24;
} BattleCameraChooseOrbitSpeedOwner;

typedef struct BattleCameraChooseOrbitSpeedBody {
    u8 pad_00[0x2C];
    BattleCameraChooseOrbitSpeedVec3 direction_2C;
    BattleCameraChooseOrbitSpeedVec3 rotation_38;
    u8 pad_44[0x30];
    BattleCameraChooseOrbitSpeedOwner *owner_74;
    u8 pad_78[0x10];
    f32 amplitude_88;
    BattleCameraChooseOrbitSpeedVec3 first_8C;
    BattleCameraChooseOrbitSpeedVec3 second_98;
    u8 pad_A4[0x30];
    f32 angle_D4;
    f32 speed_D8;
    f32 acceleration_DC;
    u8 pad_E0[0x14];
    BattleCameraChooseOrbitSpeedVec3 goal_F4;
} BattleCameraChooseOrbitSpeedBody;

extern const f32 lbl_80348748;
extern const f32 lbl_8034874C;
extern const f32 lbl_80348754;
extern const f32 lbl_80348760;

extern BattleCameraChooseOrbitSpeedOwner *battle_character_resolve_partner(BattleCameraChooseOrbitSpeedOwner *owner);
extern f32 battle_distance_3d(BattleCameraChooseOrbitSpeedVec3 *first, BattleCameraChooseOrbitSpeedVec3 *second);
extern void battle_camera_offset_with_z_and_rotation(BattleCameraChooseOrbitSpeedVec3 *output, BattleCameraChooseOrbitSpeedVec3 *first, BattleCameraChooseOrbitSpeedVec3 *second, f32 angle_x, f32 angle_y, f32 distance);
extern f32 angle_sine_16bit(s32 angle);
extern void direction_angles_from_a_to_b(BattleCameraChooseOrbitSpeedVec3 *direction, BattleCameraChooseOrbitSpeedVec3 *rotation, BattleCameraChooseOrbitSpeedVec3 *position);
extern f32 battle_camera_nearest_candidate_radius(BattleCameraChooseOrbitSpeedVec3 *position, s16 index, BattleCameraChooseOrbitSpeedVec3 *object_position, s8 *result);

static inline void fn_8005174C_place(BattleCameraChooseOrbitSpeedBody *body)
{
    f32 distance = battle_distance_3d(&body->first_8C, &body->second_98);

    battle_camera_offset_with_z_and_rotation(&body->goal_F4, &body->first_8C, &body->second_98, lbl_80348748, body->speed_D8,
                lbl_8034874C * (body->amplitude_88 - distance));
    body->speed_D8 += body->acceleration_DC;
    body->goal_F4.y += body->amplitude_88 * angle_sine_16bit((s32)(lbl_80348754 * body->angle_D4)) + 30.0f;
    if (body->goal_F4.y < 3.75f) {
        body->goal_F4.y = 3.75f;
    }
    direction_angles_from_a_to_b(&body->direction_2C, &body->rotation_38, &body->goal_F4);
}

void battle_camera_choose_orbit_speed(BattleCameraChooseOrbitSpeedBody *body)
{
    s8 result;
    BattleCameraChooseOrbitSpeedOwner *other;
    BattleCameraChooseOrbitSpeedOwner *owner;
    s16 i;
    s16 owner_id;
    s16 other_id;
    f32 speed;
    f32 best_speed;
    f32 best;
    f32 score;

    best = lbl_80348748;
    speed = body->speed_D8;
    owner = body->owner_74;
    best_speed = speed;
    other = battle_character_resolve_partner(owner);
    owner_id = owner->middle_24->data_4C->id_00;
    other_id = other->middle_24->data_4C->id_00;
    for (i = 0; i < 12; i++) {
        body->speed_D8 = speed;
        fn_8005174C_place(body);
        score = battle_camera_nearest_candidate_radius(&owner->middle_24->position_1C, owner_id, &body->goal_F4, &result);
        score += battle_camera_nearest_candidate_radius(&other->middle_24->position_1C, other_id, &body->goal_F4, &result);
        if (score >= best) {
            best_speed = speed;
            best = score;
        }
        speed += lbl_80348760;
    }
    body->speed_D8 = best_speed;
    fn_8005174C_place(body);
}
