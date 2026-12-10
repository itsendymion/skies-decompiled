/* Id valid for a 45-entry table (0..44). Called by the unrecovered ship_record_init_from_template. */
int ship_stats_table_id_valid(int arg0) {
    int result = 0;

    if (arg0 >= 0 && arg0 < 0x2D) {
        result = 1;
    }

    return result;
}
