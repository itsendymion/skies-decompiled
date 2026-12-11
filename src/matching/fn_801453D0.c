typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipBattleCreateTableState {
    u8 pad_00[4];
    s16 mode_04;
    s16 id_06;
    s16 value_08;
    s16 id_0A;
    s16 value_0C;
    s16 id_0E;
    s16 value_10;
    s16 id_12;
    s16 value_14;
    u8 pad_16[2];
    s32 value_18;
    s32 value_1C;
    u8 *values_20;
    u8 *values_24;
    u8 setting_28;
} ShipBattleCreateTableState;

extern u8 party_derived_stats[];
extern ShipBattleCreateTableState *ship_battle_table;
extern s32 ship_card_play_kind;
extern ShipBattleCreateTableState *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern u8 *ship_party_record(void);
extern u8 *ship_side_records(void);

void ship_battle_create_table(void *unused)
{
    ship_battle_table = arena_allocate_counted_flagged_list0(1, 0xAB4);
    ship_battle_table->setting_28 = party_derived_stats[0x2D4];
    ship_battle_table->mode_04 = 0;
    ship_battle_table->value_18 = 0;
    ship_battle_table->value_1C = 0;
    ship_battle_table->id_06 = -1;
    ship_battle_table->value_08 = 0;
    ship_battle_table->id_0A = -1;
    ship_battle_table->value_0C = 0;
    ship_battle_table->id_0E = -1;
    ship_battle_table->value_10 = 0;
    ship_battle_table->id_12 = -1;
    ship_battle_table->value_14 = 0;
    {
        u8 *values = ship_party_record();
        u8 *other = ship_side_records();

        ship_battle_table->values_20 = values + 0x238;
        ship_battle_table->values_24 = other;
    }
    ship_card_play_kind = 0;
}
