extern unsigned char *ship_choice_grid;

/* Set grid panel payload byte +2 (menus pass 0 or 1). */
void ship_grid_panel_set_byte_02(int arg0) {
    unsigned char *inner = *(unsigned char **)(ship_choice_grid + 0x24);
    inner[2] = arg0;
}
