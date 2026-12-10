typedef signed short s16;
typedef signed int s32;

typedef struct Fn8002CA54Input {
    char pad_0[8];
    s32 delta;
} Fn8002CA54Input;

extern s16 *party_spirit;

static inline s16 clamp_delta(s16 limit, s16 current, s32 delta) {
    current += delta;
    if (limit < current) {
        current = limit;
    }
    return current;
}

void battle_effect_add_spirit(Fn8002CA54Input *input) {
    s16 *state = party_spirit;
    s16 result = clamp_delta(state[3], state[4], input->delta);

    state[4] = result;
    party_spirit[5] = result;
}
