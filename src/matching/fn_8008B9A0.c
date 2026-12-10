typedef struct Fn8008B9A0State {
    unsigned char pad[0x14];
    int value0;
    int value1;
} Fn8008B9A0State;

int battle_ai_hp_at_most_half(int unused, Fn8008B9A0State* state) {
    int value1 = state->value1;
    int value0 = state->value0;
    int half = value1 / 2;

    return !(half < value0);
}
