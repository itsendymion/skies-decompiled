typedef struct Fn8008B948State {
    unsigned char pad[0x14];
    int value0;
    int value1;
} Fn8008B948State;

int battle_ai_hp_at_most_tenth(int unused, Fn8008B948State *state) {
    int value1 = state->value1;
    int value0 = state->value0;

    return value1 / 10 >= value0;
}
