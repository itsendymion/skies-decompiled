typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct State {
    char pad_00[0x10];
    u32 flags_10;
    f32 value_14;
    s16 start_18;
    char pad_1A[2];
    s16 end_1C;
    char pad_1E[4];
    s16 kind_22;
} State;

typedef struct SourceState {
    s8 kind_00;
} SourceState;

typedef struct Owner {
    char pad_00[0x1C];
    Vec3f vector_1C;
    char pad_28[0x24];
    SourceState *state_4C;
} Owner;

typedef struct Source {
    char pad_00[0x24];
    Owner *owner_24;
} Source;

typedef struct Object {
    char pad_00[0x20];
    Vec3f position_20;
    Vec3f first_2C;
    Vec3f second_38;
    char pad_44[0x24];
    u32 flags_68;
    char pad_6C[4];
    s16 frame_70;
    char pad_72[2];
    Source *source_74;
    char pad_78[0x10];
    f32 scale_88;
    char pad_8C[0x4C];
    f32 value_D8;
    f32 delta_DC;
    char pad_E0[0x2E];
    s16 phase_10E;
    char pad_110[0x68];
    State *state_178;
} Object;

extern const f32 lbl_80348748;
extern const f32 lbl_8034875C;
extern const f32 lbl_80348780;
extern const f32 lbl_803487CC;
extern const f32 lbl_803487D0;
extern void *battle_character_resolve_partner(Source *source);
extern void battle_camera_install_body(s32 mode, Object *object);
extern void battle_character_scaled_position(Vec3f *current, s32 kind, f32 value, f32 scale);
extern void battle_character_last_node_position(void *source, Vec3f *previous);
extern void battle_vector_copy(Vec3f *source, Vec3f *destination);
extern void direction_angles_from_a_to_b(Vec3f *angles, Vec3f *previous, Vec3f *current);
extern void battle_characters_set_fade_near_eye(s8 kind, s32 mode);
extern void battle_character_unfade(s32 kind, s32 mode);
extern void battle_status_window_reset_forward(void);
extern void battle_status_window_show_or_hide_gated(s8 kind, s32 mode);

static inline Source *ChooseMotionSource(Object *object) {
    switch (object->state_178->kind_22) {
    case 7: case 8:
        if (object->state_178->flags_10 & 0x40000000) return object->source_74;
        return (Source *)battle_character_resolve_partner(object->source_74);
    default:
        if (object->state_178->flags_10 & 0x40000000) return (Source *)battle_character_resolve_partner(object->source_74);
        return object->source_74;
    }
}

void battle_camera_action_look_at(Object *object) {
    Source *source;
    SourceState *source_state;
    f32 scale;

    source = ChooseMotionSource(object);

    source_state = source->owner_24->state_4C;

    switch (object->state_178->kind_22) {
    case 7: case 9: default:
        scale = lbl_80348780;
        break;
    case 8: case 18:
        scale = lbl_803487CC;
        break;
    }
    scale *= lbl_803487D0;

    switch (object->phase_10E) {
    case 0:
        if (object->frame_70 < object->state_178->start_18) {
            break;
        }

        battle_camera_install_body(1, object);
        object->value_D8 = lbl_80348748;
        battle_character_scaled_position(&object->position_20, source_state->kind_00,
                    object->value_D8, scale);
        object->position_20.y += object->state_178->value_14;

        if (object->state_178->flags_10 & 0x08000000) {
            object->position_20.y = object->state_178->value_14;
            battle_vector_copy(&object->source_74->owner_24->vector_1C,
                        &object->second_38);
            object->second_38.y += object->state_178->value_14;
        } else {
            battle_character_last_node_position(source, &object->second_38);
        }

        direction_angles_from_a_to_b(&object->first_2C, &object->second_38,
                    &object->position_20);
        battle_characters_set_fade_near_eye(source_state->kind_00, -1);
        if (!(object->state_178->flags_10 & 0x10000000)) {
            battle_status_window_reset_forward();
        }
        object->phase_10E = 1;
        /* fall through */
    case 1:
        battle_characters_set_fade_near_eye(source_state->kind_00, -1);
        if (object->state_178->flags_10 & 0x20000000) {
            battle_character_scaled_position(&object->position_20, source_state->kind_00,
                        object->value_D8, scale);
            object->position_20.y += object->state_178->value_14;
            if (object->state_178->flags_10 & 0x08000000) {
                object->position_20.y = object->state_178->value_14;
                battle_vector_copy(&object->source_74->owner_24->vector_1C,
                            &object->second_38);
                object->second_38.y += object->state_178->value_14;
            } else {
                battle_character_last_node_position(source, &object->second_38);
            }
            object->value_D8 += lbl_8034875C;
        }

        direction_angles_from_a_to_b(&object->first_2C, &object->second_38,
                    &object->position_20);
        if (!(object->state_178->flags_10 & 0x10000000)) {
            if (!(object->flags_68 & 0x20000000)) {
                battle_status_window_show_or_hide_gated(source_state->kind_00, 1);
            } else {
                battle_status_window_show_or_hide_gated(source_state->kind_00, 0);
            }
        }
        break;
    }

    battle_character_unfade(source_state->kind_00, 0);
}
