typedef signed char s8;
typedef signed int s32;

typedef struct ShipRoundPullPendingRecordsRecord {
    char data[0x90];
} ShipRoundPullPendingRecordsRecord;

typedef struct ShipRoundPullPendingRecordsSlot {
    char data[0x3E];
} ShipRoundPullPendingRecordsSlot;

typedef struct ShipRoundPullPendingRecordsRow {
    char pad_00[0x28];
    s8 count_28;
    char pad_29[0x3A - 0x29];
    ShipRoundPullPendingRecordsSlot slots_3A[3];
    char pad_F4[0x124 - 0xF4];
    ShipRoundPullPendingRecordsRecord records_124[0x08];
    ShipRoundPullPendingRecordsRecord records_5A4[0x08];
} ShipRoundPullPendingRecordsRow;

extern ShipRoundPullPendingRecordsRow *ship_battle_table;
extern s32 lbl_80346F78;

extern void words_clear_block(ShipRoundPullPendingRecordsRecord *record, s32 size);
extern void ship_deal_next_card(void *slot, s32 index);
extern void ship_enemy_fill_play_record(void *slot, s32 index);

void ship_round_pull_pending_records(void)
{
    s32 i;
    s32 count;

    lbl_80346F78 = 0;
    count = ship_battle_table->count_28;
    for (i = 0; i < count; i++) {
        ship_battle_table->records_124[i] = ship_battle_table->records_124[i + count];
        words_clear_block(&ship_battle_table->records_124[i + count], 0x90);
        ship_deal_next_card(&ship_battle_table->slots_3A[i], i);
        ship_battle_table->records_5A4[i] = ship_battle_table->records_5A4[i + count];
        words_clear_block(&ship_battle_table->records_5A4[i + count], 0x90);
        ship_enemy_fill_play_record((char *)&ship_battle_table->slots_3A[i] + 0x18, i);
    }
}
