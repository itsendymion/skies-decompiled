typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleCameraActionOrbitThenCutState {
    char pad_00[0x18];
    s16 start_18;
    char pad_1A[2];
    s16 field_1C;
    s16 field_1E;
    s16 field_20;
} BattleCameraActionOrbitThenCutState;

typedef struct BattleCameraActionOrbitThenCutSourceState {
    s8 first_00;
    char pad_01[3];
    s8 second_04;
    char pad_05[0x17];
    s16 kind_1C;
} BattleCameraActionOrbitThenCutSourceState;

typedef struct BattleCameraActionOrbitThenCutSourceOwner {
    char pad_00[0x4C];
    BattleCameraActionOrbitThenCutSourceState *state_4C;
} BattleCameraActionOrbitThenCutSourceOwner;

typedef struct BattleCameraActionOrbitThenCutSource {
    char pad_00[0x24];
    BattleCameraActionOrbitThenCutSourceOwner *owner_24;
} BattleCameraActionOrbitThenCutSource;

typedef struct BattleCameraActionOrbitThenCutObject {
    char pad_00[0x20];
    Vec3f field_20;
    Vec3f field_2C;
    Vec3f field_38;
    char pad_44[0x24];
    u32 flags_68;
    u32 field_6C;
    s16 field_70;
    u16 pad_72;
    BattleCameraActionOrbitThenCutSource *source_74;
    char pad_78[0x10];
    f32 field_88;
    Vec3f field_8C;
    Vec3f field_98;
    Vec3f field_A4;
    Vec3f field_B0;
    char pad_BC[0x18];
    f32 field_D4;
    f32 field_D8;
    f32 field_DC;
    f32 field_E0;
    char pad_E4[0x10];
    Vec3f field_F4;
    Vec3f field_100;
    s16 field_10C;
    s16 state_10E;
    char pad_110[0x64];
    s8 first_174;
    s8 second_175;
    char pad_176[2];
    BattleCameraActionOrbitThenCutState *state_178;
} BattleCameraActionOrbitThenCutObject;

extern const f32 lbl_80348748;
extern const f32 lbl_8034874C;
extern const f32 lbl_80348750;
extern const f32 lbl_80348754;
extern const f32 lbl_80348758;
extern const f32 lbl_803487B8;
extern const f32 lbl_803487BC;
extern const f32 lbl_803487C0;
extern const f32 lbl_803487C4;

extern void battle_character_resolve_partner(void *object);
extern int battle_character_exists(int id);
extern void battle_camera_install_body(int selector, void *object);
extern f32 battle_distance_3d(f32 *first, f32 *second);
extern void battle_camera_offset_with_z_and_rotation(Vec3f *output, Vec3f *first, Vec3f *second, f32 angle_x,
                        f32 angle_z, f32 offset_z);
extern f32 angle_sine_16bit(int value);
extern void direction_angles_from_a_to_b(Vec3f *output, Vec3f *first, Vec3f *second);
extern void battle_vector_copy(Vec3f *source, Vec3f *destination);
extern void battle_camera_copy_eye(Vec3f *vector);
extern void battle_camera_copy_target(Vec3f *vector);
extern void battle_vector_subtract(Vec3f *first, Vec3f *second, Vec3f *difference);
extern void battle_character_scaled_position(Vec3f *current, int kind, f32 value, f32 scale);
extern void battle_character_last_node_position(void *source, Vec3f *previous);
extern void battle_characters_set_fade_near_eye(s8 first, s8 second);
extern void battle_character_unfade(int id, int value);
extern void battle_characters_unfade_all(int value);
extern void battle_status_window_show_or_hide_gated(s8 id, int value);
extern void battle_status_window_set_step_gated(s8 id, int value);
extern void battle_vector_add(f32 *delta, Vec3f *value);

#pragma fp_contract on
void battle_camera_action_orbit_then_cut(BattleCameraActionOrbitThenCutObject *object) {
    BattleCameraActionOrbitThenCutSourceState *source_state = object->source_74->owner_24->state_4C;

    battle_character_resolve_partner(object->source_74);

    if (object->state_10E != 0) {
        if (!battle_character_exists(object->first_174) || !battle_character_exists(object->second_175)) {
            object->state_10E = 3;
        }
    }

    switch (object->state_10E) {
    case 0:
        if (object->field_70 < object->state_178->start_18) {
            goto function_end;
        }

        object->first_174 = source_state->first_00;
        object->second_175 = source_state->second_04;
        battle_camera_install_body(1, object);
        {
            f32 distance = battle_distance_3d(&object->field_8C.x, &object->field_98.x);
            battle_camera_offset_with_z_and_rotation(&object->field_F4, &object->field_8C, &object->field_98,
                        lbl_80348748, object->field_D8,
                        lbl_8034874C * (object->field_88 - distance));
        }
        object->field_D8 += object->field_DC;
        object->field_F4.y +=
            object->field_88 * angle_sine_16bit((int)(lbl_80348754 * object->field_D4)) +
            30.0f;
        if (object->field_F4.y < 3.75f) {
            object->field_F4.y = 3.75f;
        }
        direction_angles_from_a_to_b(&object->field_2C, &object->field_38, &object->field_F4);
        battle_vector_copy(&object->field_38, &object->field_100);

        if (source_state->kind_1C == 6) {
            battle_camera_copy_eye(&object->field_20);
            battle_camera_copy_target(&object->field_38);
            if (object->state_178->field_20 != 0) {
                battle_vector_subtract(&object->field_20, &object->field_F4, &object->field_A4);
                object->field_A4.x /= object->state_178->field_20;
                object->field_A4.y /= object->state_178->field_20;
                object->field_A4.z /= object->state_178->field_20;
                battle_vector_subtract(&object->field_38, &object->field_100, &object->field_B0);
                object->field_B0.x /= object->state_178->field_20;
                object->field_B0.y /= object->state_178->field_20;
                object->field_B0.z /= object->state_178->field_20;
            } else {
                battle_vector_copy(&object->field_F4, &object->field_20);
                battle_vector_copy(&object->field_100, &object->field_38);
            }
            direction_angles_from_a_to_b(&object->field_2C, &object->field_38, &object->field_20);
            object->field_10C = object->state_178->field_1E;
            goto state1_setup;
        } else {
            BattleCameraActionOrbitThenCutSource *source = object->source_74;
            battle_character_scaled_position(&object->field_20, source->owner_24->state_4C->first_00,
                        lbl_80348748, lbl_80348748);
            battle_character_last_node_position(source, &object->field_38);
            if (object->state_178->field_20 != 0) {
                battle_vector_subtract(&object->field_20, &object->field_F4, &object->field_A4);
                object->field_A4.x /= object->state_178->field_20;
                object->field_A4.y /= object->state_178->field_20;
                object->field_A4.z /= object->state_178->field_20;
                battle_vector_subtract(&object->field_38, &object->field_100, &object->field_B0);
                object->field_B0.x /= object->state_178->field_20;
                object->field_B0.y /= object->state_178->field_20;
                object->field_B0.z /= object->state_178->field_20;
            } else {
                battle_vector_copy(&object->field_F4, &object->field_20);
                battle_vector_copy(&object->field_100, &object->field_38);
            }
            direction_angles_from_a_to_b(&object->field_2C, &object->field_38, &object->field_20);
            object->field_10C = object->state_178->field_1E;
        }

    state1_setup:
        battle_characters_set_fade_near_eye(source_state->first_00, -1);
        object->state_10E = 1;
    case 1:
        if (object->field_10C != 0) {
            object->field_10C--;
            battle_characters_set_fade_near_eye(source_state->first_00, -1);
            battle_character_unfade(source_state->first_00, 0);
            battle_status_window_show_or_hide_gated(source_state->first_00, 0);
            goto function_end;
        }
        object->field_10C = object->state_178->field_20;
        battle_characters_set_fade_near_eye(source_state->first_00, source_state->second_04);
        battle_character_unfade(source_state->first_00, 0);
        battle_character_unfade(source_state->second_04, 0);
        object->state_10E = 2;
        battle_status_window_show_or_hide_gated(source_state->first_00, 1);
        battle_status_window_set_step_gated(source_state->first_00, 1);
        goto function_end;
    case 2:
        if (object->field_10C != 0) {
            battle_characters_set_fade_near_eye(source_state->first_00, source_state->second_04);
            battle_vector_add(&object->field_A4.x, &object->field_20);
            battle_vector_add(&object->field_B0.x, &object->field_38);
            direction_angles_from_a_to_b(&object->field_2C, &object->field_38, &object->field_20);
            object->field_10C--;
        } else {
            battle_characters_set_fade_near_eye(source_state->first_00, source_state->second_04);
            battle_status_window_show_or_hide_gated(source_state->second_04, 1);
        }
        goto state2_done;
    case 3:
        goto state2_done;
    default:
        goto function_end;
    }

state2_done:
    battle_character_unfade((int)source_state->first_00, 0);
    battle_character_unfade((int)source_state->second_04, 0);

function_end:;
}
