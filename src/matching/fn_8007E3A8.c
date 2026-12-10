typedef unsigned int u32;

typedef struct Fn8007E3A8State {
    char pad_00[0x08];
    u32 flags_08;
    char pad_0C[0x08];
    float value_14;
} Fn8007E3A8State;

extern Fn8007E3A8State battle_stage_state;
extern float lbl_80348AC0;

int battle_stage_start_fade_bit29(u32 arg0) {
    Fn8007E3A8State *state = &battle_stage_state;
    u32 flags = state->flags_08;

    if (flags & 0x20000000u) {
        return 2;
    }
    if (flags & 0x10000000u) {
        return 1;
    }

    arg0 &= 0xFFFFu;
    state->flags_08 = flags | 0x20000000u;
    state->value_14 = lbl_80348AC0 / (float)arg0;
    return 0;
}
