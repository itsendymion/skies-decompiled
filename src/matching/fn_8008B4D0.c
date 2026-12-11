typedef signed short s16;
typedef unsigned int u32;

typedef struct {
    char pad_00[0x6];
    s16 value_06;
    s16 value_08;
} BattleAiSpiritIsFullRecord;

extern BattleAiSpiritIsFullRecord *party_spirit;

/* AI condition (ai_tests[18]): party_spirit value_06 == value_08
 * (both differences non-negative).
 */
u32 battle_ai_spirit_is_full(void) {
    s16 lhs = party_spirit->value_06;
    s16 rhs = party_spirit->value_08;
    int forward = rhs - lhs;
    int backward = lhs - rhs;

    return (u32)__cntlzw((u32)(forward | backward) >> 31) >> 5;
}
