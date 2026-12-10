typedef signed char s8;

extern int flag_425_test(s8 selector);
extern int flag_40f_test(s8 selector);

int crew_role_shown_member(int index) {
    int selector = index * 2;

    if (flag_40f_test((s8)selector) == 0) {
        if (flag_40f_test((s8)(selector + 1)) == 0) {
            return -1;
        }
        return selector + 1;
    }

    if (flag_40f_test((s8)(selector + 1)) == 0) {
        return selector;
    }
    if (flag_425_test((s8)selector) == 0) {
        return selector + 1;
    }
    return selector;
}
