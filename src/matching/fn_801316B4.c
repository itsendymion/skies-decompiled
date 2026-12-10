extern unsigned char *ship_choice_grid;

/* Set the grid panel's byte 0: 1 hides it, 0 lets ship_grid_panel_task draw it. */
void ship_choice_grid_show_or_hide(int arg0) {
    unsigned char *outer = ship_choice_grid;

    if (outer != 0) {
        unsigned char *inner = *(unsigned char **)(outer + 0x24);
        inner[0] = arg0;
    }
}
