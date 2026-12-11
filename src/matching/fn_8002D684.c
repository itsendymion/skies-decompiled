typedef struct {
    char pad0[0x34];
    short field_34[6];
    char pad40[0x20];
    short field_60[16];
    char pad80[0xa];
    short field_8a[5];
    char pad94[0xc];
    short field_a0[6];
} BattleRecordZeroModifiersObj;

extern void battle_record_recompute_derived_stats(BattleRecordZeroModifiersObj* obj);

/*
 * Zeroes a battle record's stat modifier arrays (+0x34[6], +0x60[16],
 * +0x8A[5], +0xA0[6]) and recomputes the derived stats.
 */
void battle_record_zero_modifiers(BattleRecordZeroModifiersObj* obj) {
    obj->field_34[0] = 0;
    obj->field_34[1] = 0;
    obj->field_34[2] = 0;
    obj->field_34[3] = 0;
    obj->field_34[4] = 0;
    obj->field_34[5] = 0;
    obj->field_60[0] = 0;
    obj->field_60[1] = 0;
    obj->field_60[2] = 0;
    obj->field_60[3] = 0;
    obj->field_60[4] = 0;
    obj->field_60[5] = 0;
    obj->field_60[6] = 0;
    obj->field_60[7] = 0;
    obj->field_60[8] = 0;
    obj->field_60[9] = 0;
    obj->field_60[10] = 0;
    obj->field_60[11] = 0;
    obj->field_60[12] = 0;
    obj->field_60[13] = 0;
    obj->field_60[14] = 0;
    obj->field_60[15] = 0;
    obj->field_8a[0] = 0;
    obj->field_8a[1] = 0;
    obj->field_8a[2] = 0;
    obj->field_8a[3] = 0;
    obj->field_8a[4] = 0;
    obj->field_a0[0] = 0;
    obj->field_a0[1] = 0;
    obj->field_a0[2] = 0;
    obj->field_a0[3] = 0;
    obj->field_a0[4] = 0;
    obj->field_a0[5] = 0;
    battle_record_recompute_derived_stats(obj);
}
