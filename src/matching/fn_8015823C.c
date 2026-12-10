typedef signed int s32;
typedef signed short s16;

typedef struct Fn8015823CState {
    s32 field_00;
    s16 field_04;
    s16 field_06;
} Fn8015823CState;

void ship_state_header_clear(Fn8015823CState *state) {
    state->field_00 = 0;
    state->field_06 = 0;
    state->field_04 = 0;
}
