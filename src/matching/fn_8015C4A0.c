extern signed char *ship_battle_table;

/*
 * Returns a signed byte of route row `arg1` in the 0x3E-stride table
 * ship_battle_table: +0x3A for selector 0, else +0x52 (sibling ship_match_row_byte_3f_or_57).
 */
int ship_match_row_byte_3a_or_52(int arg0, int arg1) {
    if (arg0 == 0) {
        return ship_battle_table[arg1 * 0x3e + 0x3a];
    }

    return ship_battle_table[arg1 * 0x3e + 0x52];
}
