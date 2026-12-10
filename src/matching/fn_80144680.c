typedef signed char s8;
typedef signed int s32;

typedef struct Fn80144680Record {
    char data[0x90];
} Fn80144680Record;

typedef struct Fn80144680Slot {
    char data[0x3E];
} Fn80144680Slot;

typedef struct Fn80144680Row {
    char pad_00[0x28];
    s8 count_28;
    char pad_29[0x3A - 0x29];
    Fn80144680Slot slots_3A[3];
    char pad_F4[0x124 - 0xF4];
    Fn80144680Record records_124[0x08];
    Fn80144680Record records_5A4[0x08];
} Fn80144680Row;

extern Fn80144680Row *ship_battle_table;
extern s32 lbl_80346F78;

extern void words_clear_block(Fn80144680Record *record, s32 size);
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
