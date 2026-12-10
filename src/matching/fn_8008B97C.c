typedef struct Fn8008B97CState {
    unsigned char pad[0x14];
    int value0;
    int value1;
} Fn8008B97CState;

int battle_ai_hp_at_most_quarter(int unused, Fn8008B97CState* state) {
    int value1 = state->value1;
    int value0 = state->value0;
    int quarter = value1 / 4;

    return !(quarter < value0);
}
