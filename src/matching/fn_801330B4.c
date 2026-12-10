extern unsigned char *ship_menu_panel;

/* Set menu-panel payload word 3 (+0x0C). */
void ship_menu_panel_set_word3(int value) {
    unsigned char *state = ship_menu_panel;

    if (state != 0) {
        unsigned int *inner = *(unsigned int **)(state + 0x24);
        inner[3] = value;
    }
}
