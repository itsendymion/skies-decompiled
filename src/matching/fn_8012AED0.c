extern unsigned char *ship_status_gauge;

/* Sets the status HUD hide byte (+0x00): ship_status_gauge_state_step draws only while it is
   0. Null-safe. */
void ship_status_hud_set_hide(int arg0) {
    unsigned char *outer = ship_status_gauge;
    if (outer != 0) {
        unsigned char *inner = *(unsigned char **)(outer + 0x24);
        inner[0] = arg0;
    }
}
