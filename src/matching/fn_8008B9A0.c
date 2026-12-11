typedef struct BattleAiHpAtMostHalfState {
    unsigned char pad[0x14];
    int value0;
    int value1;
} BattleAiHpAtMostHalfState;

int battle_ai_hp_at_most_half(int unused, BattleAiHpAtMostHalfState* state) {
    int value1 = state->value1;
    int value0 = state->value0;
    int half = value1 / 2;

    return !(half < value0);
}
