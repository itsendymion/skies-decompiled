extern signed char *ship_hit_cells;
extern char ship_hit_cell_kind_error[];

extern void ship_diagnostic_format(char *message, int index);

/* Script command 2 (ship_script_float_handlers): stores the four kinds of hit-collision
 * cell (a, b, c) and invalidates the cached cell so ship_resource_slots_refresh refreshes. */
void ship_script_set_hit_cell_kinds(void *unused, float *values) {
    int index0 = (int)values[0];
    int index1 = (int)values[1];
    int index2 = (int)values[2];
    int value0 = (int)values[3];
    int value1 = (int)values[4];
    int value2 = (int)values[5];
    int value3 = (int)values[6];
    /* "hit-collision count over": reported, but the value is still stored */
    if (value0 >= 0x20) {
        ship_diagnostic_format(ship_hit_cell_kind_error, value0);
    }
    if (value1 >= 0x20) {
        ship_diagnostic_format(ship_hit_cell_kind_error, value1);
    }
    if (value2 >= 0x20) {
        ship_diagnostic_format(ship_hit_cell_kind_error, value2);
    }
    if (value3 >= 0x20) {
        ship_diagnostic_format(ship_hit_cell_kind_error, value3);
    }

    /* presence; -1 coordinates force the ship_resource_slots_refresh refresh */
    ship_hit_cells[0] = 1;
    ship_hit_cells[1] = -1;
    ship_hit_cells[2] = -1;
    ship_hit_cells[3] = -1;

    ship_hit_cells[(index1 << 3) + (index2 << 2) + (index0 << 5) + 6] = value0;
    ship_hit_cells[(index1 << 3) + (index2 << 2) + (index0 << 5) + 7] = value1;
    ship_hit_cells[(index1 << 3) + (index2 << 2) + (index0 << 5) + 8] = value2;
    ship_hit_cells[(index1 << 3) + (index2 << 2) + (index0 << 5) + 9] = value3;
}
