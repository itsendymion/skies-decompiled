typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct State {
    s16 field_00;
    s16 field_02;
    f32 field_04;
    f32 field_08;
    u32 field_0C;
    s16 field_10;
    s16 field_12;
    s16 field_14;
    s16 field_16;
    char pad_18[0x18];
    s16 field_30;
    s16 field_32;
    char pad_34[2];
    s16 field_36;
    s16 field_38;
    s16 field_3A;
    s16 field_3C;
    s16 field_3E;
    u32 field_40;
    u32 field_44;
    u32 field_48;
    f32 field_4C;
    f32 field_50;
    u16 field_54;
    u8 field_56;
} State;

extern const f32 lbl_80349C88;
extern const f32 lbl_80349C8C;

int message_window_reset_state(State *state) {
    state->field_3E = 0;
    state->field_36 = 0;
    state->field_38 = 0;
    state->field_44 = 0;
    state->field_40 = 0;
    state->field_48 = 0xFFC0C0C0;
    state->field_3C = 1;
    state->field_4C = lbl_80349C8C;
    state->field_50 = lbl_80349C8C;
    state->field_00 = 0;
    state->field_10 = 0x20;
    state->field_12 = 0x178;
    state->field_02 = 0;
    state->field_14 = 10;
    state->field_16 = 10;
    state->field_30 = 0;
    state->field_32 = -24;
    state->field_04 = lbl_80349C88;
    state->field_08 = lbl_80349C8C;
    state->field_36 = 0;
    state->field_38 = 0;
    state->field_56 = 0;
    state->field_54 = 0;
    state->field_3A = 0;
    state->field_0C = 0xA00A0A0A;
    return 1;
}
