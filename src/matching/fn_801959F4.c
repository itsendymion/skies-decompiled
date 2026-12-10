typedef unsigned int u32;

extern u32 menu_page_records[];

/*
 * Clears words 0..20 of each of the 22 0x78-byte menu page records in
 * menu_page_records (0xA50 bytes total); words 21..29 are preserved.
 */
void field_menu_clear_page_records(void) {
    u32 *entry = menu_page_records;
    int i;

    for (i = 0; i < 0x16; i++) {
        /* Word order below is the retail store schedule; it has no semantic effect. */
        entry[0] = 0;
        entry[1] = 0;
        entry[2] = 0;
        entry[3] = 0;
        entry[4] = 0;
        entry[5] = 0;
        entry[6] = 0;
        entry[7] = 0;
        entry[8] = 0;
        entry[13] = 0;
        entry[14] = 0;
        entry[15] = 0;
        entry[16] = 0;
        entry[9] = 0;
        entry[10] = 0;
        entry[11] = 0;
        entry[12] = 0;
        entry[17] = 0;
        entry[18] = 0;
        entry[19] = 0;
        entry[20] = 0;
        entry += 0x1E;
    }
}
