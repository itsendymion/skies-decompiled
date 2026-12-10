typedef signed char s8;
typedef signed int s32;

/*
 * Reserved ship stat getter (card luck): validates the ship record and its
 * id (0..4) but returns 0 on every path (retail). Callers pass two
 * arguments; the third formal only serves as the result local.
 */
s32 ship_stats_reserved_zero(s8 *arg0, void *arg1, s32 result) {
    result = 0;

    if ((arg0 != 0) && (arg1 != 0)) {
        s32 valid = 0;

        arg0 = (s8 *)(s32)arg0[0];
        if (((s32)arg0 >= 0) && ((s32)arg0 < 5)) {
            valid = 1;
        }
        if (valid != 0) {
            result = 0;
        }
    }

    return result;
}
