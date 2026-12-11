typedef unsigned int u32;

typedef struct BattleRecordIsAbleRecord {
    char pad_00[0x1C];
    u32 flags_1C;
} BattleRecordIsAbleRecord;

/* Returns 1 when the combatant record is non-null and has neither flag
   0x2000 nor 0x100 set in flags_1C (the battle_slot_is_able test on a record). */
u32 battle_record_is_able(BattleRecordIsAbleRecord* record) {
    if (record != 0 && (record->flags_1C & 0x2100) == 0) {
        return 1;
    }

    return 0;
}
