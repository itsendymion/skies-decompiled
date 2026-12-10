extern unsigned char *ship_menu_panel;

/* Set menu-panel payload word 2 (+0x08). */
void ship_menu_panel_set_word2(int value) {
    unsigned char *state = ship_menu_panel;

    if (state != 0) {
        unsigned int *inner = *(unsigned int **)(state + 0x24);
        inner[2] = value;
    }
}
