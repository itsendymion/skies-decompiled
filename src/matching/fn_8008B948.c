typedef struct BattleAiHpAtMostTenthState {
    unsigned char pad[0x14];
    int value0;
    int value1;
} BattleAiHpAtMostTenthState;

int battle_ai_hp_at_most_tenth(int unused, BattleAiHpAtMostTenthState *state) {
    int value1 = state->value1;
    int value0 = state->value0;

    return value1 / 10 >= value0;
}
