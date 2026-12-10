extern unsigned char *ship_status_gauge;

/* Sets the status HUD state byte (+0x01) run by ship_status_gauge_state_step; 1 resets the
   HUD. Null-safe. */
void ship_status_hud_set_state(int arg0) {
    unsigned char *outer = ship_status_gauge;
    if (outer != 0) {
        unsigned char *inner = *(unsigned char **)(outer + 0x24);
        inner[1] = arg0;
    }
}
