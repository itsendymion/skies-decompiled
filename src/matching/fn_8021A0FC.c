/* Equipment slot index valid (0..4). */
int ship_stats_equipment_slot_valid(int arg0) {
    int result = 0;

    if (arg0 >= 0 && arg0 < 5) {
        result = 1;
    }

    return result;
}
