extern void *ship_choice_grid;

typedef struct ShipChoiceGridSetCellValueEntryTable {
    unsigned char pad0[0x89];
    unsigned char values[1][4];
} ShipChoiceGridSetCellValueEntryTable;

void ship_choice_grid_set_cell_value(signed char row, signed char column, unsigned char value) {
    ShipChoiceGridSetCellValueEntryTable *table = *(ShipChoiceGridSetCellValueEntryTable **)((unsigned char *)ship_choice_grid + 0x24);
    table->values[(int)row][(int)column] = value;
}
