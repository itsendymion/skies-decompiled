typedef signed short s16;
typedef signed int s32;

typedef struct Fn8002C8FCInput {
    char pad_0[8];
    s32 delta_8;
} Fn8002C8FCInput;

typedef struct Fn8002C8FCRecord {
    char pad_0[0x1C];
    s32 flags_1C;
} Fn8002C8FCRecord;

extern Fn8002C8FCRecord *battle_members[];
extern s16 * party_spirit;

static inline s16 clamp_delta(s16 limit, s16 current, s32 delta) {
    current += delta;
    if (limit < current) {
        current = limit;
    }
    return current;
}

void battle_effect_add_spirit_set_status_1(Fn8002C8FCInput *input, s16 index) {
    Fn8002C8FCRecord *record = battle_members[index];
    s16 *state;
    s16 result;

    record->flags_1C |= 1;
    state = party_spirit;
    result = clamp_delta(state[3], state[4], input->delta_8);
    state[4] = result;
    party_spirit[5] = result;
}
