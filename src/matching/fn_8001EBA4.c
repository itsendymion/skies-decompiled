typedef signed short s16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8001EBA4Record {
    s16 field_00;
    s16 type_02;
    s16 field_04;
    s16 value_06;
    u32 flags_08;
    s16 field_0C;
    s16 field_0E;
    f32 value_10;
    u32 field_14;
} Fn8001EBA4Record;

typedef struct Fn8001EBA4State {
    unsigned char pad_00[0x06];
    s16 type_06;
    unsigned char pad_08[0x5C];
    s16 value_64;
    unsigned char pad_66[0x76];
    Fn8001EBA4Record *records_DC;
    unsigned char pad_E0[0x0C];
    u32 flags_EC;
    u32 flags_F0;
    unsigned char pad_F4[0x110];
    s16 alternate_204;
} Fn8001EBA4State;

typedef struct Fn8001EBA4Middle {
    unsigned char pad_00[0x4C];
    Fn8001EBA4State *state_4C;
} Fn8001EBA4Middle;

typedef struct Fn8001EBA4Root {
    unsigned char pad_00[0x24];
    Fn8001EBA4Middle *middle_24;
} Fn8001EBA4Root;

/* Same ABI as the battle_character_blend_into_motion definition (middle, index, entry, variant, first, speed);
   this unit declares the float arguments first, which sets their evaluation order. */
extern int battle_character_blend_into_motion(f32 first, f32 speed, Fn8001EBA4Middle *middle, s16 value, s16 entry,
                       s16 variant);
extern void battle_state_unwrap_rotation_keys(Fn8001EBA4Root *root);

int battle_actor_start_motion(Fn8001EBA4Root *root, s16 mode) {
    Fn8001EBA4Middle *middle = root->middle_24;
    Fn8001EBA4State *state = middle->state_4C;
    s16 value;
    f32 scale;

    if (state->value_64 == mode) {
        return 0;
    }

    if ((state->type_06 == 2 || state->type_06 == 7) && state->alternate_204 != 0) {
        value = state->records_DC[state->alternate_204].value_06;
    } else {
        value = state->records_DC[mode].value_06;
    }

    scale = state->records_DC[mode].value_10;
    if (scale < 1.0f && (state->flags_F0 & 0x40000)) {
        scale = 5.0f;
    }
    if (battle_character_blend_into_motion(0.0f, 1.0f / scale, middle, value,
                    state->records_DC[mode].field_00, state->records_DC[mode].field_0C) != 0) {
        state->flags_EC |= 0x80000000;
        battle_state_unwrap_rotation_keys(root);
    }
    state->value_64 = -1;
    return 1;
}
