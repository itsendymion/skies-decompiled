extern unsigned char *ship_choice_grid;

/* Ask the grid-panel task to finish (state byte +0x19 = 2). */
void ship_grid_panel_request_finish(void) {
    ship_choice_grid[0x19] = 2;
}
