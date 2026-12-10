#include "battle/boot/entry_init.h"

s32 ship_item_apply_effect(s32 value, s32 kind) {
    s32 chance;
    s32 roll;
    s32 total;
    u8* row;
    u8* battle;
    u8* party;

    row = ship_item_records + ((value - 0x1E0) * 0x24);
    battle = game_progress;
    party = party_derived_stats;

    switch ((s16)kind) {
    case 0x64:
            total = *(s32*)(battle + 0x157C) + (((s16)*(s16*)(row + 0x1C)) * 10);
            *(s32*)(battle + 0x157C) = total;
            if (total > *(s32*)(party + 0x2DC)) {
                *(s32*)(battle + 0x157C) = *(s32*)(party + 0x2DC);
            }
            if ((s16)value >= 0x1E0) {
                if ((s16)value <= 0x1FD) {
                    chance = (s8)*(ship_item_records + (((s16)value) * 0x24) - 0x436C);
                    if (chance != 0) {
                        roll = game_rand();
                        roll %= 100;
                        if (chance > roll) {
                            inventory_take_item((s16)value);
                        }
                    }
                }
            }
        break;
    case 0x65:
        *(s32*)(battle + 0x157C) = *(s32*)(party + 0x2DC);
        if ((s16)value >= 0x1E0) {
            if ((s16)value <= 0x1FD) {
                chance = (s8)*(ship_item_records + (((s16)value) * 0x24) - 0x436C);
                if (chance != 0) {
                    roll = game_rand();
                    roll %= 100;
                    if (chance > roll) {
                        inventory_take_item((s16)value);
                    }
                }
            }
        }
        break;
    case 0x73:
        game_progress[0x1569] = (u8)(game_progress[0x1569] + 1);
        ship_stats_selectors_apply_shared();
        if ((s16)value >= 0x1E0) {
            if ((s16)value <= 0x1FD) {
                chance = (s8)*(ship_item_records + (((s16)value) * 0x24) - 0x436C);
                if (chance != 0) {
                    roll = game_rand();
                    roll %= 100;
                    if (chance > roll) {
                        inventory_take_item((s16)value);
                    }
                }
            }
        }
        break;
    }

    party_refresh_summary();
    return 1;
}
