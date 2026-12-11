typedef struct BattleAiHpAtMostQuarterState {
    unsigned char pad[0x14];
    int value0;
    int value1;
} BattleAiHpAtMostQuarterState;

int battle_ai_hp_at_most_quarter(int unused, BattleAiHpAtMostQuarterState* state) {
    int value1 = state->value1;
    int value0 = state->value0;
    int quarter = value1 / 4;

    return !(quarter < value0);
}
