typedef signed int s32;
typedef unsigned int u32;

/* Returns 1 when cell (row, column) of a two-column word table is not -1. */
s32 field_menu_table_cell_is_set(s32* table, s32 row, s32 column) {
    s32 value = *(s32*)((char*)table + row * 8 + column * 4);

    /* Branch-free (value != -1): both terms are non-negative only for -1. */
    return (u32)((-1 - value) | (value + 1)) >> 31;
}
