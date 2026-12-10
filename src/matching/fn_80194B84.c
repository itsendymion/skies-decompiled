typedef signed char s8;

extern int flag_425_test(s8 selector);
extern int flag_40f_test(s8 selector);

void crew_snapshot_duty_states(s8 *results) {
    s8 *output = results;
    int i;
    s8 result;

    for (i = 0; i < 0x16; i++) {
        if (flag_40f_test((s8)i) == 1) {
            if (flag_425_test((s8)i) == 1) {
                result = 1;
            } else {
                result = 0;
            }
        } else {
            result = -1;
        }
        *output++ = result;
    }
}
