typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

extern u8 ship_presets[];
extern s32 ship_stats_bonus_total(void *arg0, void *arg1, s32 arg2);

typedef struct RecordValidity {
    u8 *record;
    s32 valid;
} RecordValidity;

s32 ship_stats_channel_value(s8 *arg0, void *arg1, s32 arg2) {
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
            state.valid = 0;
            if ((arg2 >= 0) && (arg2 < 6)) {
                state.valid = 1;
            }
            if (state.valid != 0) {
                result = ((s16 *)(state.record + 0x24))[arg2];
                switch (arg2) {
                    case 0:
                        arg2 = 0x20;
                        break;
                    case 1:
                        arg2 = 0x21;
                        break;
                    case 2:
                        arg2 = 0x22;
                        break;
                    case 3:
                        arg2 = 0x23;
                        break;
                    case 4:
                        arg2 = 0x24;
                        break;
                    case 5:
                        arg2 = 0x25;
                        break;
                    default:
                        arg2 = 0x20;
                        break;
                }
                result += ship_stats_bonus_total(arg0, arg1, arg2);
            }
        }
    }

    return result;
}
