typedef signed char s8;

/* Weapon cost: signed byte +0x19 of the equipment record, or 0 for none. The
 * member and party arguments are unused. */
int ship_stats_weapon_cost(int arg0, int arg1, s8 *arg2) {
    int result = 0;

    if (arg2 != 0) {
        result = arg2[0x19];
    }

    return result;
}
