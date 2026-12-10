typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

/* Combatant stats; 0x22-byte skill entries start at +0x76 (rate at entry +4). */
typedef struct Fn80145E0CStats {
    u8 pad_00[0x40];
    s16 defense_40;
} Fn80145E0CStats;

typedef struct Fn80145E0CSlot {
    u8 pad_00[6];
    s16 enemy_power_06;
    s16 party_power_08;
    u8 pad_0A[0x34];
} Fn80145E0CSlot;

typedef struct Fn80145E0CBattle {
    u8 pad_00[0x20];
    Fn80145E0CStats *stats_20;
    Fn80145E0CStats *stats_24;
    u8 pad_28[4];
    Fn80145E0CSlot slots_2C[1];
} Fn80145E0CBattle;

typedef struct Fn80145E0CArt {
    s16 power_00;
    s16 cost_02;
    s16 rate_04;
    u8 pad_06[4];
} Fn80145E0CArt;

typedef struct Fn80145E0CArts {
    u8 pad_00[0x32];
    Fn80145E0CArt arts_32[7];
    u8 pad_78[0x78 - 0x32 - 7 * 10];
} Fn80145E0CArts;

typedef struct Fn80145E0CAction {
    u8 pad_00[0x01];
    s8 target_01;
    u8 pad_02[0x01];
    s8 kind_03;
    u8 pad_04[0x01];
    s8 level_05;
    u8 pad_06[0x01];
    s8 flag_07;
} Fn80145E0CAction;

extern Fn80145E0CBattle *ship_battle_table;
extern Fn80145E0CArts ship_templates[];

extern s32 game_rand(void);

s32 ship_roll_card_miss(Fn80145E0CAction *action, s32 index)
{
    s32 power;
    s32 rate;
    s32 defense;
    s32 chance;

    if (action->target_01 == 0) {
        rate = *(s16 *)((u8 *)ship_battle_table->stats_20 + action->level_05 * 0x22 + 0x7A);
        defense = ship_battle_table->stats_24->defense_40;
        power = ship_battle_table->slots_2C[index].party_power_08;
    } else {
        rate = ship_templates[action->kind_03].arts_32[action->level_05].rate_04;
        defense = ship_battle_table->stats_20->defense_40;
        power = ship_battle_table->slots_2C[index].enemy_power_06;
    }
    if (rate == -1) {
        action->flag_07 = 1;
        return 1;
    }
    chance = (100 - rate + defense) / 2;
    power = power * chance;
    if (game_rand() % 100 > power / 10) {
        action->flag_07 = 1;
        return 1;
    }
    action->flag_07 = 0;
    return 0;
}
