extern unsigned char *ship_choice_grid;

/* Set the grid panel's selected choice (payload +0xAD). */
void ship_grid_panel_set_selected_choice(int arg0) {
    unsigned char *inner = *(unsigned char **)(ship_choice_grid + 0x24);
    inner[0xAD] = arg0;
}
