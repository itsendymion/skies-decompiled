typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Angles {
    s32 x;
    s32 y;
    s32 z;
} Angles;

typedef struct BattleCameraActionSetupState {
    char pad_00[0x10];
    s32 flags_10;
    char pad_14[0x0E];
    s16 mode_22;
} BattleCameraActionSetupState;

typedef struct BattleCameraActionSetupInnerState {
    char pad_00[4];
    u8 index_04;
    char pad_05[0x157];
    f32 value_15C;
} BattleCameraActionSetupInnerState;

typedef struct BattleCameraActionSetupInner {
    char pad_00[0x4C];
    BattleCameraActionSetupInnerState *state_4C;
} BattleCameraActionSetupInner;

typedef struct BattleCameraActionSetupContext {
    char pad_00[0x24];
    BattleCameraActionSetupInner *inner_24;
} BattleCameraActionSetupContext;

typedef struct BattleCameraActionSetupObjectRef {
    char pad_00[0x24];
    BattleCameraActionSetupInner *inner_24;
} BattleCameraActionSetupObjectRef;

typedef struct BattleCameraActionSetupObject {
    char pad_00[0x20];
    Vec3f field_20;
    Vec3f field_2C;
    Vec3f field_38;
    char pad_44[0x24];
    u32 flags_68;
    char pad_6C[8];
    BattleCameraActionSetupContext *context_74;
    char pad_78[4];
    s8 indices_7C[8];
    f32 field_84;
    f32 field_88;
    Vec3f first_8C;
    Vec3f second_98;
    char pad_A4[0x30];
    f32 field_D4;
    f32 field_D8;
    char pad_DC[0x0C];
    Vec3f field_E8;
    char pad_F4[0x80];
    s16 field_174;
    BattleCameraActionSetupState *state_178;
} BattleCameraActionSetupObject;

extern const f32 lbl_80348748;
extern const f32 lbl_8034874C;
extern const f32 lbl_80348758;
extern const f32 lbl_80348764;
extern const f32 lbl_80348768;
extern const double lbl_80348770;
extern const double lbl_80348778;
extern const f32 lbl_80348780;
extern const f32 lbl_80348784;
extern const f32 lbl_80348788;
extern const f32 lbl_8034878C;
extern const f32 lbl_80348790;
extern const f32 lbl_80348794;
extern const double lbl_80348798;

extern void battle_area_query_lanes(BattleCameraActionSetupContext *context, s8 *indices,
                        s16 count, s16 arg3);
extern BattleCameraActionSetupObjectRef *battle_character_find_by_id_or_first(u8 index);
extern int game_rand(void);
extern void vec3_scaled_gap_reduce(Vec3f *first, Vec3f *second, Vec3f *output);
extern void battle_vector_copy(Vec3f *source, Vec3f *destination);
extern void direction_angles_from_a_to_b(Angles *angles, Vec3f *first, Vec3f *second);
extern f32 battle_camera_farthest_pair_of_candidates(BattleCameraActionSetupContext *context, s8 *indices,
                       Vec3f *first, Vec3f *second);
extern f32 battle_camera_highest_of_candidates(BattleCameraActionSetupContext *context, s8 *indices, Vec3f *output);

void battle_camera_action_setup(BattleCameraActionSetupObject *object)
{
    BattleCameraActionSetupInnerState *inner_state = object->context_74->inner_24->state_4C;
    s16 angle = 0;
    f32 other_value;

    switch (object->state_178->mode_22) {
    case 0: case 1: {
        int i;
        for (i = 0; i < 8; i++) object->indices_7C[i] = -1;
        object->indices_7C[0] = inner_state->index_04;
        object->field_88 = battle_camera_farthest_pair_of_candidates(object->context_74, object->indices_7C,
                                     &object->first_8C, &object->second_98);
        break;
    }
    case 4:
        battle_area_query_lanes(object->context_74, object->indices_7C, 1, 0);
        object->field_88 = battle_camera_farthest_pair_of_candidates(object->context_74, object->indices_7C,
                                     &object->first_8C, &object->second_98);
        break;
    case 5:
        battle_area_query_lanes(object->context_74, object->indices_7C, 3, 0);
        object->field_88 = battle_camera_farthest_pair_of_candidates(object->context_74, object->indices_7C,
                                     &object->first_8C, &object->second_98);
        break;
    }

    switch (object->state_178->mode_22) {
    case 0: case 1: case 4: case 5:
        object->field_88 += lbl_80348768 * object->field_88 + lbl_80348764;
        battle_camera_highest_of_candidates(object->context_74, object->indices_7C, &object->field_E8);
        break;
    }

    switch (object->state_178->mode_22) {
    case 1: case 4: case 5: {
        Angles angles;
        Vec3f first;
        vec3_scaled_gap_reduce(&object->first_8C, &object->second_98, &object->field_38);
        battle_vector_copy(&object->second_98, &first);
        first.y = object->field_E8.y;
        direction_angles_from_a_to_b(&angles, &object->field_38, &first);
        object->field_D4 = (f32)(lbl_80348770 * (double)(s32)(u16)angles.x / lbl_80348778);
        object->field_D4 *= lbl_8034874C;
        object->field_D8 = lbl_80348780 * (f32)(game_rand() % 7) + lbl_80348780;
        break;
    }
    case 0: {
        BattleCameraActionSetupInnerState *other_state =
            battle_character_find_by_id_or_first(inner_state->index_04)->inner_24->state_4C;
        f32 other_height = other_state->value_15C;
        f32 own_height = inner_state->value_15C;
        f32 difference = own_height - other_height;
        other_value = other_height;
        if (difference < lbl_80348748) difference = lbl_80348784 * difference;
        if (difference < lbl_80348758) {
            other_value *= lbl_8034874C;
            angle = (s16)(game_rand() % 4 + 8);
        } else if (own_height > other_height) {
            angle = (s16)(game_rand() % 2 + 4);
        } else {
            angle = (s16)(game_rand() % 2 + 2);
        }
        switch (angle) {
        case 0: case 4: case 8:
            object->field_D8 = lbl_80348788;
            break;
        case 1: case 5: case 9:
            object->field_D8 = lbl_8034878C;
            break;
        case 2: case 6: case 10:
            object->field_D8 = lbl_80348790;
            break;
        case 3: case 7: case 11:
            object->field_D8 = lbl_80348794;
            break;
        }
        break;
    }
    }

    switch (object->state_178->mode_22) {
    case 1: case 4: case 5: {
        Vec3f first, second;
        battle_vector_copy(&object->first_8C, &first);
        first.y = inner_state->value_15C;
        battle_vector_copy(&object->second_98, &second);
        second.y = object->field_E8.y;
        vec3_scaled_gap_reduce(&first, &second, &object->field_38);
        object->field_38.y *= lbl_8034874C;
        break;
    }
    case 0: {
        Vec3f first, second;
        battle_vector_copy(&object->first_8C, &first);
        first.y = inner_state->value_15C;
        battle_vector_copy(&object->second_98, &second);
        second.y = other_value;
        vec3_scaled_gap_reduce(&first, &second, &object->field_38);
        break;
    }
    }

    switch (object->state_178->mode_22) {
    case 0: {
        Angles angles;
        switch (angle) {
        case 0: case 1: case 6: case 7:
            direction_angles_from_a_to_b(&angles, &object->field_38, &object->field_E8);
            break;
        default:
            direction_angles_from_a_to_b(&angles, &object->field_E8, &object->field_38);
            break;
        }
        object->field_D4 = (f32)(lbl_80348770 * (double)(s32)(u16)angles.x / lbl_80348778);
        break;
    }
    }
}
