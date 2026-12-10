typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct StateRecord {
    s16 field_00;
    s16 type_02;
    s16 field_04;
    s16 value_06;
    u32 flags_08;
    unsigned char pad_0C[8];
    f32 value_14;
} StateRecord;

typedef struct State {
    unsigned char pad_00[6];
    s16 mode_06;
    s16 field_08;
    unsigned char pad_0A[0xD2];
    StateRecord *records_DC;
    unsigned char pad_E0[4];
    s16 index_E4;
    unsigned char pad_E6[0x11E];
    s16 alternate_204;
} State;

typedef struct Middle {
    unsigned char pad_00[0x4C];
    State *state_4C;
} Middle;

typedef struct Root {
    unsigned char pad_00[0x24];
    Middle *middle_24;
} Root;

extern f32 lbl_80348A70;

extern int battle_character_switch_motion(Middle *middle, u16 value, f32 first, f32 second,
                       u32 flags, s16 mode, s16 field);

int battle_character_restart_looping_motion(Root *root) {
    Middle *middle = root->middle_24;
    State *state = middle->state_4C;
    s16 value;
    f32 first;
    f32 second;
    u32 flags;
    u16 selected;
    s16 field;

    if (state->records_DC[state->index_E4].type_02 != 1) {
        return 0;
    }

    if ((state->mode_06 == 2 || state->mode_06 == 7) &&
        state->alternate_204 != 0) {
        value = state->records_DC[state->alternate_204].value_06;
    } else {
        value = state->records_DC[state->index_E4].value_06;
    }

    first = lbl_80348A70;
    second = state->records_DC[state->index_E4].value_14;
    flags = state->records_DC[state->index_E4].flags_08;
    selected = (u16)value;
    field = state->field_08;
    battle_character_switch_motion(middle, selected, first, second, flags,
                 state->mode_06, field);
    return 1;
}
