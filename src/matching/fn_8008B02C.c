typedef struct Fn8008B02CRecord {
    char pad_0x0[0x14];
    int field_0x14;
    int field_0x18;
} Fn8008B02CRecord;

extern Fn8008B02CRecord *battle_members[];

int battle_slot_is_able(signed char index);

/* AI condition (ai_tests[38]): some present enemy has
 * +0x18 >= +0x14 * 2 (HP at most half of max if +0x14/+0x18 are HP/max).
 */
int battle_ai_any_enemy_hp_at_most_half(void) {
    Fn8008B02CRecord **records = &battle_members[4];
    int index;

    for (index = 4; index <= 0xB; index++, records++) {
        if (battle_slot_is_able((signed char)index) != 0) {
            Fn8008B02CRecord *record = *records;

            if (record->field_0x18 >= record->field_0x14 * 2) {
                return 1;
            }
        }
    }

    return 0;
}
