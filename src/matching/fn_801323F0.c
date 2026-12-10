extern unsigned char *ship_third_panel;

/* Ask the third panel task (ship_third_panel) to finish (state byte +0x19 = 2). */
void ship_third_panel_request_finish(void) {
    ship_third_panel[0x19] = 2;
}
