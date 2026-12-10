extern signed char* ship_battle_table;

int ship_match_row_byte_3f_or_57(int selector, int index) {
    if (selector == 0) {
        return ship_battle_table[index * 0x3E + 0x3F];
    }

    return ship_battle_table[index * 0x3E + 0x57];
}
