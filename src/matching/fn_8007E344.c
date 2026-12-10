typedef unsigned int u32;

typedef struct State {
    char pad_00[8];
    u32 flags_08;
    char pad_0C[8];
    float value_14;
} State;

extern State battle_stage_state;
extern float lbl_80348AB4;

int battle_stage_start_fade_bit28(u32 arg0) {
    State *state = &battle_stage_state;
    u32 flags = state->flags_08;

    if (flags & 0x10000000u) {
        return 1;
    }

    arg0 &= 0xFFFFu;
    state->flags_08 = flags & 0xDFFFFFFFu;
    state->flags_08 |= 0x10000000u;
    state->value_14 = lbl_80348AB4 / (float)arg0;
    return 0;
}
