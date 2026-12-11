typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct ShipStatsWeaponSlotFillOutput {
    s16 first;
    s16 second;
    s8 value_4;
    s8 value_5;
} ShipStatsWeaponSlotFillOutput;

extern s8 ship_cannon_records[];
extern s32 ship_stats_part_attack_value(void *arg0, void *arg1, s8 *arg2);
extern s32 ship_stats_part_hit_value(void *arg0, void *arg1, s8 *arg2);

void ship_stats_weapon_slot_fill(ShipStatsWeaponSlotFillOutput *arg0, s16 *arg1, s8 *arg2, s32 arg3) {
    s32 value;
    s32 valid;
    s8 *record;

    if (arg0 == 0) {
        return;
    }

    if (arg1 != 0) {
        valid = 0;

        if ((arg3 >= 0) && (arg3 < 5)) {
            valid = 1;
        }
        if (valid != 0) {
            value = arg1[arg3 + 0xC];

            valid = 0;
            if ((value >= 0x190) && (value <= 0x1B7)) {
                valid = 1;
            }
            if (valid != 0) {
                goto process;
            }
        }
    }

failure:
    if (arg0 != 0) {
        arg0->first = 0;
        arg0->second = 0;
        arg0->value_4 = 0;
        arg0->value_5 = 0;
    }
    return;

process:
    record = ship_cannon_records + ((value - 0x190) * 0x24);
    arg0->first = ship_stats_part_attack_value(arg1, arg2, record);
    arg0->second = ship_stats_part_hit_value(arg1, arg2, record);
    value = 0;
    if (record != 0) {
        value = record[0x18];
    }
    arg0->value_4 = value;
    value = 0;
    if (record != 0) {
        value = record[0x19];
    }
    arg0->value_5 = value;
}
