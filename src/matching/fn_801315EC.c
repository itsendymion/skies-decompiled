extern unsigned char *ship_choice_grid;

/* Set grid panel payload byte +3. */
void ship_grid_panel_set_byte_03(int arg0) {
    unsigned char *inner = *(unsigned char **)(ship_choice_grid + 0x24);
    inner[3] = arg0;
}
