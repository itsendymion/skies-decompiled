typedef unsigned int u32;

typedef struct Fn800785ECRecord {
    char pad_00[0x1C];
    u32 flags_1C;
} Fn800785ECRecord;

/* Returns 1 when the combatant record is non-null and has neither flag
   0x2000 nor 0x100 set in flags_1C (the battle_slot_is_able test on a record). */
u32 battle_record_is_able(Fn800785ECRecord* record) {
    if (record != 0 && (record->flags_1C & 0x2100) == 0) {
        return 1;
    }

    return 0;
}
