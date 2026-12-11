typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipApplySlotScoreGauge {
    u8 pad_00[0x14];
    s32 max_14;
    s32 current_18;
} ShipApplySlotScoreGauge;

typedef struct ShipApplySlotScoreRecord {
    u8 pad_00[2];
    s16 value_02;
    u8 pad_04[4];
    s32 gain_08;
    s32 loss_0C;
    u8 pad_10[0x80];
} ShipApplySlotScoreRecord;

typedef struct ShipApplySlotScoreSlot {
    s16 status_00;
    u8 pad_02[0xA];
    s8 active_0C;
    u8 pad_0D[0x1A];
    s8 ship_27;
    u8 pad_28[0x3E - 0x28];
} ShipApplySlotScoreSlot;

typedef struct ShipApplySlotScoreStatus {
    u8 pad_00[0x2E];
    s16 status_2E;
    u8 pad_30[0x3E - 0x30];
} ShipApplySlotScoreStatus;

typedef struct ShipApplySlotScoreBonus {
    s16 id;
    s16 value;
} ShipApplySlotScoreBonus;

typedef struct ShipApplySlotScoreShip {
    u8 pad_00[0x64];
    s32 value_64;
    s32 value_68;
    ShipApplySlotScoreBonus bonuses_6C[3];
} ShipApplySlotScoreShip;

typedef union ShipApplySlotScoreState {
    struct {
        u8 pad_00[4];
        s16 phase_04;
        ShipApplySlotScoreBonus bonuses_06[3];
        u8 pad_12[6];
        s32 value_18;
        s32 value_1C;
        ShipApplySlotScoreGauge *player_20;
        ShipApplySlotScoreGauge *enemy_24;
        u8 pad_28[6];
        ShipApplySlotScoreSlot slots_2E[3];
        u8 pad_E8[0x124 - 0xE8];
        ShipApplySlotScoreRecord player_records_124[8];
        ShipApplySlotScoreRecord enemy_records_5A4[8];
} f;
    ShipApplySlotScoreStatus rows[3];
} ShipApplySlotScoreState;

typedef struct ShipApplySlotScoreParty {
    u8 pad_00[6];
    s16 max_06;
    s16 current_08;
} ShipApplySlotScoreParty;

extern ShipApplySlotScoreState *ship_battle_table;
extern s32 ship_card_play_kind;
extern const ShipApplySlotScoreShip ship_templates[];
extern s32 (*ship_bonus_conditions[])(void);

extern ShipApplySlotScoreParty *ship_party_record(void);

static inline void apply_ship(const ShipApplySlotScoreShip *ship)
{
    s32 i;
    s32 id;

    ship_battle_table->f.phase_04 = 1;
    ship_card_play_kind = 1;
    ship_battle_table->f.value_1C = ship->value_68;
    ship_battle_table->f.value_18 = ship->value_64;
    for (i = 0; i < 3; i++) {
        ship_battle_table->f.bonuses_06[i].id = -1;
        id = ship->bonuses_6C[i].id;
        if (id != -1 && id < 8 && ship_bonus_conditions[id]() != 0) {
            ship_battle_table->f.bonuses_06[i].id = ship->bonuses_6C[i].value;
            ship_battle_table->f.bonuses_06[i].value = 1;
        }
    }
}

s32 ship_apply_slot_score(s32 slot, s32 side)
{
    s8 *entry;
    s32 index;
    ShipApplySlotScoreGauge *player;
    ShipApplySlotScoreGauge *enemy;
    s8 (*rows)[0x3E];
    ShipApplySlotScoreParty *party;

    player = ship_battle_table->f.player_20;
    enemy = ship_battle_table->f.enemy_24;
    if (side == 0) {
        player->current_18 += ship_battle_table->f.player_records_124[slot].gain_08;
        enemy->current_18 -= ship_battle_table->f.enemy_records_5A4[slot].loss_0C;
        party = ship_party_record();
        party->current_08 += ship_battle_table->f.player_records_124[slot].value_02;
        if (party->current_08 > party->max_06) {
            party->current_08 = party->max_06;
        }
        if (party->current_08 < 0) {
            party->current_08 = 0;
        }
    } else {
        player->current_18 -= ship_battle_table->f.player_records_124[slot].loss_0C;
        enemy->current_18 += ship_battle_table->f.enemy_records_5A4[slot].gain_08;
    }
    if (player->current_18 > player->max_14) {
        player->current_18 = player->max_14;
    }
    if (player->current_18 <= 0) {
        player->current_18 = 0;
        ship_battle_table->rows[slot].status_2E = 2;
        ship_card_play_kind = 3;
        ship_battle_table->f.phase_04 = 3;
        return 2;
    }
    if (enemy->current_18 > enemy->max_14) {
        enemy->current_18 = enemy->max_14;
    }
    rows = (s8 (*)[0x3E])ship_battle_table;
    entry = rows[slot];
    if (entry[0x3A] != 0 && enemy->current_18 <= 0) {
        index = entry[0x55];
        enemy->current_18 = 0;
        ship_battle_table->rows[slot].status_2E = 1;
        apply_ship(&ship_templates[index]);
        return 1;
    }
    return 0;
}
