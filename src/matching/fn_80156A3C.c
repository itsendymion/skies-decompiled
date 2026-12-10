extern int ship_next_id_range;
extern char ship_id_range_full_message[];
extern void debug_print_compiled_out(char *message, ...);

int ship_id_range_reserve_30(void) {
    if (ship_next_id_range >= 0xFDE8) {
        debug_print_compiled_out(ship_id_range_full_message);
    }

    ship_next_id_range += 0x1E;
    return ship_next_id_range - 0x1E;
}
