typedef signed short s16;
typedef unsigned int u32;

typedef struct {
    char pad_00[0x6];
    s16 value_06;
    s16 value_08;
} BattleAiSpiritAtMostHalfRecord;

extern BattleAiSpiritAtMostHalfRecord *party_spirit;

/* AI condition (ai_tests[19]): shared gauge check
 * value_06 >= value_08 * 2 on party_spirit, written as CodeWarrior's
 * branchless signed >= expansion (a clear sign bit gives 1).
 */
u32 battle_ai_spirit_at_most_half(void) {
    BattleAiSpiritAtMostHalfRecord *record = party_spirit;
    int rhs = record->value_08;
    int lhs = record->value_06;
    int shifted = rhs << 1;
    int half;

    rhs = shifted ^ lhs;
    half = rhs >> 1;
    rhs &= shifted;
    rhs = half - rhs;

    return (u32)__cntlzw((u32)rhs >> 31) >> 5;
}
