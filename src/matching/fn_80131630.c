extern void* ship_choice_grid;

/* Set slots[row][column][0] of the grid panel's 8x4x4 slot grid, which
   starts at payload +9. */
void ship_choice_grid_set_slot(signed char row, signed char column, unsigned char value) {
    unsigned char* table = *(unsigned char**)((unsigned char*)ship_choice_grid + 0x24);
    table[(int)row * 0x10 + (int)column * 4 + 9] = value;
}
