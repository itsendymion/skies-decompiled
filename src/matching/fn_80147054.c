typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipCardApplyStatSide {
    char pad_00[0x56];
    s16 stat_56;
} ShipCardApplyStatSide;

typedef struct ShipCardApplyStatRow {
    s16 flags_00[2];
    char pad_04[0x1C];
    ShipCardApplyStatSide *left_20;
    ShipCardApplyStatSide *right_24;
} ShipCardApplyStatRow;

typedef struct ShipCardApplyStatAction {
    s8 kind_00;
    s8 target_01;
    char pad_02[0x05];
    s8 state_07;
    s16 id_08;
} ShipCardApplyStatAction;

typedef struct ShipCardApplyStatSkill {
    char pad_00[0x13];
    s8 level_13;
    char pad_14[0x10];
} ShipCardApplyStatSkill;

extern ShipCardApplyStatRow *ship_battle_table;
extern const u8 magic_records[];
extern const ShipCardApplyStatSkill ship_item_records[];

void ship_card_apply_stat(ShipCardApplyStatAction *action)
{
    ShipCardApplyStatRow *row;
    ShipCardApplyStatSide *side;
    s16 *flags;
    s32 index;

    if (action->target_01 == 0) {
        row = ship_battle_table;
        side = row->right_24;
        flags = &row->flags_00[1];
    } else {
        row = ship_battle_table;
        side = row->left_20;
        flags = &row->flags_00[0];
    }
    switch (action->kind_00) {
    case 2:
    default:
        return;
    case 3:
    case 4:
    case 7:
        break;
    case 5:
        if (action->state_07 == 0) {
            return;
        }
        if (action->state_07 == 4) {
            return;
        }
        if (side->stat_56 > (s8)magic_records[action->id_08 * 0x30 + 0x29]) {
            action->state_07 = 0;
            return;
        }
        action->state_07 = 1;
        side->stat_56 = (s8)magic_records[action->id_08 * 0x30 + 0x29];
        *flags |= 8;
        return;
    case 1:
        index = action->id_08 - 0x1E0;
        if (side->stat_56 > ship_item_records[index].level_13) {
            action->state_07 = 0;
            return;
        }
        action->state_07 = 1;
        side->stat_56 = ship_item_records[index].level_13;
        *flags |= 8;
        return;
    }
}
