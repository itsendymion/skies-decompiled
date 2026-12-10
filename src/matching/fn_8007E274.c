typedef unsigned int u32;

typedef struct Fn8007E274State {
    char pad_00[8];
    u32 flags_08;
    char pad_0C[4];
    float value_10;
} Fn8007E274State;

extern Fn8007E274State battle_stage_state;
extern float lbl_80348AB4;

int battle_stage_start_fade_bit30(u32 arg0) {
    Fn8007E274State *state = &battle_stage_state;
    u32 flags = state->flags_08;

    if (flags & 0x40000000u) {
        return 1;
    }

    arg0 &= 0xFFFFu;
    state->flags_08 = flags & 0x7FFFFFFFu;
    state->flags_08 |= 0x40000000u;
    state->value_10 = lbl_80348AB4 / (float)arg0;
    return 0;
}
