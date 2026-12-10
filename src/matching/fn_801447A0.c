typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn801447A0Entry {
    s16 value_00;
    u8 pad_02[2];
    s16 extra_04;
    u8 pad_06[0x22 - 6];
} Fn801447A0Entry;

typedef struct Fn801447A0Gauge {
    u8 pad_00[0x1C];
    s16 attack_1C;
    u8 pad_1E[2];
    s16 defense_20;
    u8 pad_22[0x1E];
    s16 speed_40;
    u8 pad_42[0x34];
    Fn801447A0Entry entries_76[5];
} Fn801447A0Gauge;

typedef struct Fn801447A0State {
    u8 pad_00[0x20];
    Fn801447A0Gauge *player_20;
    Fn801447A0Gauge *enemy_24;
    u8 pad_28;
    u8 flags_29;
    u8 flags_2A;
} Fn801447A0State;

typedef struct Fn801447A0Party {
    u8 pad_00[6];
    s16 max_06;
    s16 current_08;
    u8 pad_0A[2];
    s16 gain_0C;
} Fn801447A0Party;

extern Fn801447A0State *ship_battle_table;

extern Fn801447A0Party *ship_party_record(void);
extern u8 *ship_side_records(void);
extern void ship_timed_effects_step(u8 *block, s32 side);

static inline void weaken_gauge(Fn801447A0Gauge *gauge)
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
    Fn801447A0Party *party;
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
