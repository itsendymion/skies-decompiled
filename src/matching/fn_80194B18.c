typedef signed char s8;

extern int flag_425_test(s8 selector);
extern int flag_40f_test(s8 selector);

int crew_member_is_on_duty(int selector) {
    int i;

    for (i = 0; i < 0x16; i++) {
        if (flag_40f_test((s8)i) == 1) {
            flag_425_test((s8)i);
        }
    }

    if (flag_425_test((s8)selector) == 1) {
        return 1;
    }
    return 0;
}
