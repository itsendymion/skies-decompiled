typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

extern s32 ship_member4_second_kind_available(void);
extern u8 *ship_party_record(void);

s32 ship_value_meets_threshold(s32 arg0) {
    s32 success;
    s32 threshold;
    s32 result = 0;
    u8 *state;
    s8 *control;
    s32 enabled;

    if (ship_member4_second_kind_available() != 0) {
        success = 0;
        threshold = 0x64;
        state = ship_party_record();
        control = (s8 *)(state + 0x238);
        enabled = 0;
        if (control != 0 && control[0xFC] >= 0) {
            enabled = 1;
        }
        if (enabled != 0) {
            threshold = 0x64;
            control = (s8 *)(state + 0x320);
            if (control != 0) {
                threshold = control[0x1F] + control[0x20];
            }
        }
        if (arg0 >= threshold) {
            success = 1;
        }
        if (success != 0) {
            result = 1;
        }
    }

    return result;
}
