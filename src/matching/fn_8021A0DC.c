/* Weapon id valid (0x190..0x1B7); ship_weapon_info_fill then indexes ship_cannon_records[id - 0x190]. */
int ship_stats_weapon_id_valid(int arg0) {
    int result = 0;

    if (arg0 >= 0x190 && arg0 <= 0x1B7) {
        result = 1;
    }

    return result;
}
