extern unsigned char *ship_menu_panel;

/* Set menu-panel payload word 4 (+0x10). */
void ship_menu_panel_set_word4(int value) {
    unsigned char *state = ship_menu_panel;

    if (state != 0) {
        unsigned int *inner = *(unsigned int **)(state + 0x24);
        inner[4] = value;
    }
}
