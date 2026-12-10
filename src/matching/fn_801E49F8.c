extern int ship_stats_selector_id_valid(int arg0);
extern unsigned int event_flag_bits[];

/* Clears flag 0x425 + index in the game flag bitmap when index is 0..0x15. */
void flag_425_clear(int arg0) {
    if (ship_stats_selector_id_valid(arg0) != 0) {
        unsigned int bit = arg0 + 0x425;
        event_flag_bits[bit >> 5] &= ~(1 << (bit & 0x1F));
    }
}
