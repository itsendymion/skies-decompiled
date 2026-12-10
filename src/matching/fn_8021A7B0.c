typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

extern u8 ship_presets[];
extern s32 ship_stats_bonus_total(void *arg0, void *arg1, s32 arg2);

typedef struct RecordValidity {
    u8 *record;
    s32 valid;
} RecordValidity;

s32 ship_stats_value_with_context(s8 *arg0, void *arg1) {
    s32 result = 0;

    if ((arg0 != 0) && (arg1 != 0)) {
        RecordValidity state;
        s32 index = arg0[0];

        state.record = 0;
        state.valid = (s32)state.record;
        if ((index >= 0) && (index < 5)) {
            state.valid = 1;
        }
        if (state.valid != 0) {
            state.record = ship_presets + (index * 0x64);
        }
        if (state.record != 0) {
            result = *(s32 *)(state.record + 0x40);
            result += ship_stats_bonus_total(arg0, arg1, 7);
        }
    }

    return result;
}
