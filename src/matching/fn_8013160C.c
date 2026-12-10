extern void *ship_choice_grid;

typedef struct Fn8013160CEntryTable {
    unsigned char pad0[0x89];
    unsigned char values[1][4];
} Fn8013160CEntryTable;

void ship_choice_grid_set_cell_value(signed char row, signed char column, unsigned char value) {
    Fn8013160CEntryTable *table = *(Fn8013160CEntryTable **)((unsigned char *)ship_choice_grid + 0x24);
    table->values[(int)row][(int)column] = value;
}
