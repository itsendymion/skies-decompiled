typedef signed char s8;

/* Returns the number of set bits in arg0 (popcount over bits 0..31). */
s8 field_menu_count_set_bits(int arg0) {
    s8 count = 0;
    int i;

    for (i = 0; i < 32; i++) {
        if (arg0 & (1 << i)) {
            count++;
        }
    }

    return count;
}
