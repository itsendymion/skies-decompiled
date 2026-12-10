/* Selector id valid (0..21); guards the event_flag_bits selector flag bits. */
int ship_stats_selector_id_valid(int arg0) {
    int result = 0;

    if (arg0 >= 0 && arg0 < 0x16) {
        result = 1;
    }

    return result;
}
