typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipBattleEndRoundEntry {
    s16 value_00;
    u8 pad_02[2];
    s16 extra_04;
    u8 pad_06[0x22 - 6];
} ShipBattleEndRoundEntry;

typedef struct ShipBattleEndRoundGauge {
    u8 pad_00[0x1C];
    s16 attack_1C;
    u8 pad_1E[2];
    s16 defense_20;
    u8 pad_22[0x1E];
    s16 speed_40;
    u8 pad_42[0x34];
    ShipBattleEndRoundEntry entries_76[5];
} ShipBattleEndRoundGauge;

typedef struct ShipBattleEndRoundState {
    u8 pad_00[0x20];
    ShipBattleEndRoundGauge *player_20;
    ShipBattleEndRoundGauge *enemy_24;
    u8 pad_28;
    u8 flags_29;
    u8 flags_2A;
} ShipBattleEndRoundState;

typedef struct ShipBattleEndRoundParty {
    u8 pad_00[6];
    s16 max_06;
    s16 current_08;
    u8 pad_0A[2];
    s16 gain_0C;
} ShipBattleEndRoundParty;

extern ShipBattleEndRoundState *ship_battle_table;

extern ShipBattleEndRoundParty *ship_party_record(void);
extern u8 *ship_side_records(void);
extern void ship_timed_effects_step(u8 *block, s32 side);

static inline void weaken_gauge(ShipBattleEndRoundGauge *gauge)
{
    s32 i;

    gauge->attack_1C = (s16)(gauge->attack_1C / 1.5);
    gauge->defense_20 = (s16)(gauge->defense_20 / 1.5);
    gauge->speed_40 = (s16)(gauge->speed_40 / 1.5);
    for (i = 0; i < 5; i++) {
        gauge->entries_76[i].value_00 = (s16)(gauge->entries_76[i].value_00 / 1.5);
        if (gauge->entries_76[i].extra_04 != -1) {
            gauge->entries_76[i].extra_04 = (s16)(gauge->entries_76[i].extra_04 / 1.5);
        }
    }
}

void ship_battle_end_round(void)
{
    ShipBattleEndRoundParty *party;
    u8 *block;
    u8 flags;

    party = ship_party_record();
    block = ship_side_records();
    flags = ship_battle_table->flags_29;
    party->current_08 += party->gain_0C;
    if (flags & 0x40) {
        party->current_08 += party->gain_0C;
    }
    if (party->current_08 > party->max_06) {
        party->current_08 = party->max_06;
    }
    if (ship_battle_table->flags_29 & 1) {
        weaken_gauge(ship_battle_table->player_20);
    }
    if (ship_battle_table->flags_2A & 1) {
        weaken_gauge(ship_battle_table->enemy_24);
    }
    ship_timed_effects_step((u8 *)party + 0x238, 0);
    ship_timed_effects_step(block, 1);
    ship_battle_table->flags_29 = 0;
    ship_battle_table->flags_2A = 0;
}
