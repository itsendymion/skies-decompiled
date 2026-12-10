typedef unsigned int u32;

/* Stores value in cell (row, column) of a two-column word table (8-byte rows). */
void field_menu_store_table_cell(u32 *base, u32 row, u32 column, u32 value) {
    *(u32 *)((char *)base + row * 8 + column * 4) = value;
}
