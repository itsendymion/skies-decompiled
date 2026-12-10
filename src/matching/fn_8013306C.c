extern unsigned char *ship_menu_panel;

/* Set menu-panel payload word 6 (+0x18); ship_party_column_open_page passes the party
   stats pointer. */
void ship_menu_panel_set_stats_record(int value) {
    unsigned char *state = ship_menu_panel;

    if (state != 0) {
        unsigned int *inner = *(unsigned int **)(state + 0x24);
        inner[6] = value;
    }
}
