typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

extern u8 ship_presets[];

s32 ship_stats_value_18_capped_99(s8 *arg0, void *arg1) {
    s32 result = 0;

    if ((arg0 != 0) && (arg1 != 0)) {
        u8 *record;
        s32 valid;
        s32 index = arg0[0];

        record = (u8 *)result;
        valid = result;
        if ((index >= 0) && (index < 5)) {
            valid = 1;
        }
        if (valid != 0) {
            record = ship_presets + (index * 0x64);
        }
        if (record != 0) {
            s32 value = *(s16 *)(record + 0x18);
            value += arg0[1] * *(s16 *)(record + 0x4C);
            result = 99;
            if (value < 99) {
                result = value;
            }
        }
    }

    return result;
}
