typedef struct BattleAiAnyEnemyHpAtMostQuarterRecord {
    char pad_0x0[0x14];
    int field_0x14;
    int field_0x18;
} BattleAiAnyEnemyHpAtMostQuarterRecord;

extern BattleAiAnyEnemyHpAtMostQuarterRecord *battle_members[];

int battle_slot_is_able(signed char index);

/* AI condition (ai_tests[39]): some present enemy has
 * +0x18 >= +0x14 * 4 (HP at most a quarter of max if +0x14/+0x18 are HP/max).
 */
int battle_ai_any_enemy_hp_at_most_quarter(void) {
    BattleAiAnyEnemyHpAtMostQuarterRecord **records = &battle_members[4];
    int index;

    for (index = 4; index <= 0xB; index++, records++) {
        if (battle_slot_is_able((signed char)index) != 0) {
            BattleAiAnyEnemyHpAtMostQuarterRecord *record = *records;

            if (record->field_0x18 >= record->field_0x14 * 4) {
                return 1;
            }
        }
    }

    return 0;
}
