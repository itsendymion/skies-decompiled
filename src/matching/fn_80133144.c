extern unsigned char *ship_menu_panel;

/* Ask the menu-panel task (ship_menu_panel) to finish (state byte +0x19 = 2). */
void ship_menu_panel_request_finish(void) {
    ship_menu_panel[0x19] = 2;
}
