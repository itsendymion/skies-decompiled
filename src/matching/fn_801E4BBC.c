extern unsigned int event_flag_bits[];

/*
 * Returns 1 when flag 0x425 + index is set in the game flag bitmap
 * (no range check).
 */
int flag_425_test(signed char arg0) {
    unsigned int* table = event_flag_bits;
    unsigned int bit = (int)arg0 + 0x425;
    unsigned int value = table[bit >> 5] & (1U << (bit & 0x1F));
    return (-value | value) >> 31;
}
