typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipStatsMaximumHpRecord {
    u8 pad_00[0x14];
    s32 base_14;
    u8 pad_18[0x30];
    s32 rate_48;
    u8 pad_4C[0x18];
} ShipStatsMaximumHpRecord;

extern ShipStatsMaximumHpRecord ship_presets[];
extern s32 ship_stats_bonus_total(void *arg0, void *arg1, s32 arg2);

static inline s32 get_capped_value(s8 *arg0, void *arg1)
{
    s32 result;
    s32 value;

    result = 0;

    if ((arg0 != 0) && (arg1 != 0)) {
        ShipStatsMaximumHpRecord *record;
        s32 valid;
        s32 index;

        index = arg0[0];

        record = 0;
        valid = 0;

        if ((index >= 0) && (index < 5)) {
            valid = 1;
        }
        if (valid != 0) {
            record = &ship_presets[index];
        }
        if (record != 0) {
            value = record->base_14;
            value += ship_stats_bonus_total(arg0, arg1, 0);
            value += arg0[1] * record->rate_48;
            result = (value < 999999) ? value : 999999;
        }
    }

    return result;
}

s32 ship_stats_maximum_hp(s8 *arg0, void *arg1) {
    return get_capped_value(arg0, arg1);
}
