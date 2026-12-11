typedef struct BattleAiAnyEnemyHpAtMostHalfRecord {
    char pad_0x0[0x14];
    int field_0x14;
    int field_0x18;
} BattleAiAnyEnemyHpAtMostHalfRecord;

extern BattleAiAnyEnemyHpAtMostHalfRecord *battle_members[];

int battle_slot_is_able(signed char index);

/* AI condition (ai_tests[38]): some present enemy has
 * +0x18 >= +0x14 * 2 (HP at most half of max if +0x14/+0x18 are HP/max).
 */
int battle_ai_any_enemy_hp_at_most_half(void) {
    BattleAiAnyEnemyHpAtMostHalfRecord **records = &battle_members[4];
    int index;

    for (index = 4; index <= 0xB; index++, records++) {
        if (battle_slot_is_able((signed char)index) != 0) {
            BattleAiAnyEnemyHpAtMostHalfRecord *record = *records;

            if (record->field_0x18 >= record->field_0x14 * 2) {
                return 1;
            }
        }
    }

    return 0;
}
