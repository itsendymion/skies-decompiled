typedef signed char s8;

/* Weapon range: signed byte +0x18 of the equipment record, or 0 for none. The
 * member and party arguments are unused. */
int ship_stats_weapon_range(int arg0, int arg1, s8 *arg2) {
    int result = 0;

    if (arg2 != 0) {
        result = arg2[0x18];
    }

    return result;
}
