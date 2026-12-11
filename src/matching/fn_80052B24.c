#pragma fp_contract on
typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned long u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleCameraActionFramePairSideData {
    u8 first_00;
    u8 pad_01[3];
    u8 second_04;
    u8 pad_05[0x157];
    f32 height_15C;
} BattleCameraActionFramePairSideData;

typedef struct BattleCameraActionFramePairSideOtherState {
    u8 pad_00[0x10];
    u32 flags_10;
    u8 pad_14[4];
    s16 start_18;
} BattleCameraActionFramePairSideOtherState;

typedef struct BattleCameraActionFramePairSideOwner {
    u8 pad_00[0x24];
    struct {
        u8 pad_00[0x4C];
        BattleCameraActionFramePairSideData *data_4C;
    } *middle_24;
} BattleCameraActionFramePairSideOwner;

typedef struct BattleCameraActionFramePairSideObject {
    u8 pad_00[0x20];
    Vec3f position_20;
    Vec3f direction_2C;
    Vec3f endpoint_38;
    u8 pad_44[0x2C];
    s16 frame_70;
    u8 pad_72[2];
    BattleCameraActionFramePairSideOwner *owner_74;
    u8 pad_78[0x60];
    f32 random_D8;
    u8 pad_DC[4];
    f32 height_E0;
    u8 pad_E4[0x2A];
    s16 state_10E;
    u8 pad_110[0x64];
    union {
        s8 kind;
        u8 raw;
    } first_174;
    union {
        s8 kind;
        u8 raw;
    } second_175;
    u8 pad_176[2];
    BattleCameraActionFramePairSideOtherState *state_178;
} BattleCameraActionFramePairSideObject;

typedef struct BattleCameraActionFramePairSideOther {
    u8 pad_00[0x20];
    u8 pad_20[0x50];
    BattleCameraActionFramePairSideOtherState *state_70;
} BattleCameraActionFramePairSideOther;

extern const f32 lbl_80348748;
extern const f32 lbl_80348780;
extern const f32 lbl_803487B4;
extern const f32 lbl_803487B8;
extern const f32 lbl_803487BC;
extern const f32 lbl_803487C0;
extern const f32 lbl_803487C4;

extern void battle_character_resolve_partner(void *object);
extern int battle_character_exists(int value);
extern void battle_camera_install_body(int selector, void *object);
extern int game_rand(void);
extern void battle_characters_set_fade_near_eye(u8 first, u8 second);
extern void battle_characters_unfade_all(int value);
extern void battle_status_window_set_step_gated(u8 index, int state);
extern void battle_status_window_show_or_hide_gated(u8 index, int state);
extern void battle_character_local_position_to_world(Vec3f *output, s8 index);
extern void battle_pair_distance_transform(u8 first, u8 second, Vec3f *first_output, Vec3f *second_output);
extern f32 battle_distance_3d(f32 *first, f32 *second);
extern void battle_camera_offset_with_z_and_rotation(Vec3f *output, Vec3f *first, Vec3f *second, f32 angle_x,
                        f32 angle_z, f32 offset_z);
extern f32 battle_camera_nearest_candidate_radius(Vec3f *position, s16 index, Vec3f *object_position, s8 *result);
extern void *battle_character_find_by_id_or_first(int index);
extern void battle_vector_copy(Vec3f *input, Vec3f *output);
extern void battle_character_last_node_position(void *object, Vec3f *position);
extern void vec3_scaled_gap_reduce(Vec3f *first, Vec3f *second, Vec3f *result);
extern void direction_angles_from_a_to_b(void *output, Vec3f *first, Vec3f *second);

void battle_camera_action_frame_pair_side(BattleCameraActionFramePairSideObject *object) {
    BattleCameraActionFramePairSideData *data = object->owner_74->middle_24->data_4C;
    Vec3f first;
    Vec3f second;
    Vec3f delta;
    Vec3f first_result;
    Vec3f second_result;
    f32 distance;
    f32 first_height;
    f32 second_height;
    s8 result1, result2;

    battle_character_resolve_partner(object->owner_74);

    if (object->state_10E != 0 && (battle_character_exists(object->first_174.kind) == 0 ||
                                   battle_character_exists(object->second_175.kind) == 0)) {
        object->state_10E = 3;
    }

    switch (object->state_10E) {
    case 0:
        if (object->frame_70 >= object->state_178->start_18) {
            object->first_174.raw = data->first_00;
            object->second_175.raw = data->second_04;
            battle_camera_install_body(1, object);
            object->random_D8 = lbl_803487B4 * (f32)(game_rand() % 4) + lbl_80348780;
            battle_characters_set_fade_near_eye(data->first_00, data->second_04);
            if ((object->state_178->flags_10 & 0x10000000U) == 0) {
                battle_status_window_set_step_gated((u8)object->first_174.raw, 1);
                battle_status_window_show_or_hide_gated((u8)object->first_174.raw, 1);
                battle_status_window_show_or_hide_gated((u8)object->second_175.raw, 1);
            }
            object->state_10E = 1;
        } else {
            battle_status_window_show_or_hide_gated((u8)object->first_174.raw, 0);
            battle_status_window_show_or_hide_gated((u8)object->second_175.raw, 0);
            break;
        }

    case 1:
    case 2: {

        battle_character_local_position_to_world(&first, object->first_174.kind);
        battle_pair_distance_transform(object->first_174.raw, object->second_175.raw, &first, &second);
        distance = battle_distance_3d(&first.x, &second.x);
        battle_camera_offset_with_z_and_rotation(&object->position_20, &first, &second, lbl_80348748,
                    object->random_D8, lbl_803487BC * distance + lbl_803487B8);

        switch (object->state_10E) {
        case 1: {
            s8 second_index, first_index;
            first_index = object->first_174.kind;
            second_index = object->second_175.kind;
            battle_character_local_position_to_world(&first_result, first_index);
            battle_camera_nearest_candidate_radius(&first_result, first_index, &object->position_20, &result1);
            if ((s8)result1 >= 0 && (s8)result1 != second_index) {
                BattleCameraActionFramePairSideOwner *owner = battle_character_find_by_id_or_first((u8)result1);
                BattleCameraActionFramePairSideData *other = owner->middle_24->data_4C;

                battle_vector_copy((Vec3f *)((u8 *)owner->middle_24 + 0x1C), &first_result);
                first_height = other->height_15C;
                first_result.y = first_height;
            } else {
                first_height = lbl_80348748;
            }

            second_index = object->second_175.kind;
            first_index = object->first_174.kind;
            battle_character_local_position_to_world(&second_result, second_index);
            battle_camera_nearest_candidate_radius(&second_result, second_index, &object->position_20, &result2);
            if ((s8)result2 >= 0 && (s8)result2 != first_index) {
                BattleCameraActionFramePairSideOwner *owner = battle_character_find_by_id_or_first((u8)result2);
                BattleCameraActionFramePairSideData *other = owner->middle_24->data_4C;

                battle_vector_copy((Vec3f *)((u8 *)owner->middle_24 + 0x1C), &second_result);
                second_height = other->height_15C;
                second_result.y = second_height;
            } else {
                second_height = lbl_80348748;
            }

            if (first_height >= second_height)
                object->height_E0 = first_height;
            else
                object->height_E0 = second_height;
            object->state_10E = 2;
            break;
        }
        }

        object->position_20.y += object->height_E0;
        object->position_20.y +=
            lbl_803487B8 * (distance / lbl_803487C4) + lbl_803487C0;
        vec3_scaled_gap_reduce(&first, &second, &delta);
        battle_character_last_node_position(battle_character_find_by_id_or_first(object->first_174.raw), &first);
        battle_character_last_node_position(battle_character_find_by_id_or_first(object->second_175.raw), &second);
        vec3_scaled_gap_reduce(&first, &second, &object->endpoint_38);
        object->endpoint_38.x = delta.x;
        object->endpoint_38.z = delta.z;
        direction_angles_from_a_to_b(&object->direction_2C, &object->endpoint_38, &object->position_20);
    }

    case 3:
        battle_characters_unfade_all(0);
        battle_characters_set_fade_near_eye(data->first_00, data->second_04);
        break;
    }
}
