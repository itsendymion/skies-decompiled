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
    s16 previous_E6;
    unsigned char pad_E8[8];
    u32 flags_F0;
    unsigned char pad_F4[0x110];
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

extern int battle_actor_find_record(Middle*, s16, s16);

static inline int select_value(Root* root, s16 mode, s16 value) {
    Middle* middle = root->middle_24;
    State* state = middle->state_4C;
    int index = battle_actor_find_record(middle, mode, value);
    if (mode == 2 || mode == 7) {
        s16 selected = state->alternate_204;
        if (selected != 0) return state->records_DC[selected].value_06;
    }
    return state->records_DC[(s16)index].value_06;
}

int battle_character_start_action_motion(Root* root, s16 mode, s16 value) {
    Middle* middle = root->middle_24;
    State* state = middle->state_4C;
    int index;
    int selected;
    int result;
    if (state->flags_F0 & 0x80000) return 0;
    if (state->flags_F0 & 0x800) return 0;
    index = battle_actor_find_record(middle, mode, value);
    selected = select_value(root, mode, value);
    result = battle_character_switch_motion(middle, (u16)selected, lbl_80348A70,
        state->records_DC[(s16)index].value_14,
        state->records_DC[(s16)index].flags_08, mode, value);
    state->previous_E6 = index;
    return result;
}
