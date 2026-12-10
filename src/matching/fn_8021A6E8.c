typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

extern s32 ship_stats_bonus_total(void *arg0, void *arg1, s32 arg2);

/*
 * Ship-part attack value: the part record's base (s16 +0x14) plus the
 * ship_stats_bonus_total bonus of kind 0x30 + 0x10 * slot type (part byte +0x12, 0..3).
 */
s32 ship_stats_part_attack_value(void *arg0, void *arg1, s8 *arg2) {
    s32 result = 0;

    if (arg2 != 0) {
        result = *(s16 *)(arg2 + 0x14);
    }

    if ((arg2 != 0) && (arg0 != 0) && (arg1 != 0)) {
        s32 index = arg2[0x12];
        s32 valid = 0;

        if ((index >= 0) && (index < 4)) {
            valid = 1;
        }
        if (valid != 0) {
            /* Kinds 0x30/0x40/0x50/0x60; the default arm is unreachable. */
            switch (index) {
                case 0:
                    index = 0x30;
                    break;
                case 1:
                    index = 0x40;
                    break;
                case 2:
                    index = 0x50;
                    break;
                case 3:
                    index = 0x60;
                    break;
                default:
                    index = 0x62;
                    break;
            }
            result += ship_stats_bonus_total(arg0, arg1, index);
        }
    }

    return result;
}
