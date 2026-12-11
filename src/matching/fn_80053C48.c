typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleCameraActionOrbitResumeVec3 {
    f32 x;
    f32 y;
    f32 z;
} BattleCameraActionOrbitResumeVec3;

typedef struct BattleCameraActionOrbitResumeState {
    u8 pad_00[0x10];
    u32 flags_10;
    f32 value_14;
    s16 start_18;
    u8 pad_1A[8];
    s16 kind_22;
} BattleCameraActionOrbitResumeState;

typedef struct BattleCameraActionOrbitResumeSourceState {
    s8 kind_00;
    u8 pad_01[0x4F];
    u32 flags_50;
} BattleCameraActionOrbitResumeSourceState;

typedef struct BattleCameraActionOrbitResumeOwner {
    u8 pad_00[0x4C];
    BattleCameraActionOrbitResumeSourceState *state_4C;
} BattleCameraActionOrbitResumeOwner;

typedef struct BattleCameraActionOrbitResumeSource {
    u8 pad_00[0x24];
    BattleCameraActionOrbitResumeOwner *owner_24;
} BattleCameraActionOrbitResumeSource;

typedef struct BattleCameraActionOrbitResumeObject {
    u8 pad_00[0x20];
    BattleCameraActionOrbitResumeVec3 position_20;
    BattleCameraActionOrbitResumeVec3 first_2C;
    BattleCameraActionOrbitResumeVec3 second_38;
    u8 pad_44[0x24];
    u32 flags_68;
    u8 pad_6C[4];
    s16 frame_70;
    u8 pad_72[2];
    BattleCameraActionOrbitResumeSource *source_74;
    u8 pad_78[0x60];
    f32 value_D8;
    u8 pad_DC[0x32];
    s16 phase_10E;
    u8 pad_110[2];
    s16 id_112;
    u8 pad_114[0x60];
    s8 kind_174;
    u8 pad_175[3];
    BattleCameraActionOrbitResumeState *state_178;
} BattleCameraActionOrbitResumeObject;

typedef struct BattleCameraActionOrbitResumeGlobals {
    u8 pad_000[0x88];
    BattleCameraActionOrbitResumeObject record_88;
    u8 pad_204[0x40];
} BattleCameraActionOrbitResumeGlobals;

extern BattleCameraActionOrbitResumeGlobals battle_camera_globals;
extern const f32 lbl_80348748;
extern const f32 lbl_8034875C;

extern BattleCameraActionOrbitResumeSource *battle_character_resolve_partner(BattleCameraActionOrbitResumeSource *source);
extern void battle_camera_install_body(s32 mode, BattleCameraActionOrbitResumeObject *object);
extern void battle_character_scaled_position(BattleCameraActionOrbitResumeVec3 *current, s32 kind, f32 value, f32 scale);
extern void battle_character_last_node_position(BattleCameraActionOrbitResumeSource *source, BattleCameraActionOrbitResumeVec3 *previous);
extern void direction_angles_from_a_to_b(BattleCameraActionOrbitResumeVec3 *angles, BattleCameraActionOrbitResumeVec3 *previous, BattleCameraActionOrbitResumeVec3 *current);
extern void battle_characters_set_fade_near_eye(s8 kind, s32 mode);
extern void battle_character_unfade(s32 kind, s32 mode);
extern void battle_status_window_reset_forward(void);
extern void battle_status_window_show_or_hide_gated(s8 kind, s32 mode);

static inline BattleCameraActionOrbitResumeObject *fn_80053C48_saved(BattleCameraActionOrbitResumeObject *object)
{
    s16 id;

    id = object->id_112;
    if (battle_camera_globals.record_88.id_112 != id) {
        return 0;
    }
    switch (id) {
    case 0xF:
    case 0x10:
        if (object->kind_174 != battle_camera_globals.record_88.kind_174) {
            return 0;
        }
        return &battle_camera_globals.record_88;
    }
    return 0;
}

void battle_camera_action_orbit_resume(BattleCameraActionOrbitResumeObject *object)
{
    BattleCameraActionOrbitResumeSource *source;
    BattleCameraActionOrbitResumeSourceState *source_state;
    BattleCameraActionOrbitResumeObject *saved;

    if (object->state_178->flags_10 & 0x40000000) {
        source = battle_character_resolve_partner(object->source_74);
    } else {
        source = object->source_74;
    }
    source_state = source->owner_24->state_4C;
    if ((object->state_178->flags_10 & 0x01000000) && object->phase_10E != 0 && (source_state->flags_50 & 0x40000000)) {
        object->flags_68 |= 0x20000000U;
    }

    switch (object->phase_10E) {
    case 0:
        if (object->frame_70 < object->state_178->start_18) {
            break;
        }
        saved = fn_80053C48_saved(object);
        if (saved != 0) {
            object->value_D8 = saved->value_D8;
        } else {
            object->value_D8 = lbl_80348748;
        }
        battle_camera_install_body(1, object);
        object->kind_174 = source_state->kind_00;
        battle_character_scaled_position(&object->position_20, source->owner_24->state_4C->kind_00, object->value_D8, lbl_80348748);
        battle_character_last_node_position(source, &object->second_38);
        direction_angles_from_a_to_b(&object->first_2C, &object->second_38, &object->position_20);
        battle_characters_set_fade_near_eye(source_state->kind_00, -1);
        if (!(object->state_178->flags_10 & 0x10000000)) {
            battle_status_window_reset_forward();
        }
        object->phase_10E = 1;
        /* fall through */
    case 1:
        battle_characters_set_fade_near_eye(source_state->kind_00, -1);
        if (object->state_178->flags_10 & 0x20000000) {
            battle_character_scaled_position(&object->position_20, source->owner_24->state_4C->kind_00, object->value_D8, lbl_80348748);
            battle_character_last_node_position(source, &object->second_38);
            if (object->state_178->flags_10 & 0x02000000) {
                object->value_D8 += object->state_178->value_14;
            } else {
                object->value_D8 += lbl_8034875C;
            }
        }
        direction_angles_from_a_to_b(&object->first_2C, &object->second_38, &object->position_20);
        if (!(object->state_178->flags_10 & 0x10000000)) {
            switch (object->state_178->kind_22) {
            case 0x10:
                battle_status_window_show_or_hide_gated(source_state->kind_00, 0);
                break;
            default:
                if (!(object->flags_68 & 0x20000000)) {
                    battle_status_window_show_or_hide_gated(source_state->kind_00, 1);
                } else {
                    battle_status_window_show_or_hide_gated(source_state->kind_00, 0);
                }
                break;
            }
        }
        battle_camera_globals.record_88 = *object;
        break;
    }

    if (object->phase_10E != 0) {
        battle_character_unfade(source_state->kind_00, 0);
    }
}
