extern char *ship_fade_overlay;

/* Requests shutdown of the fade overlay task (state 2 -> 0xFF -> flag 0x40). */
void ship_fade_overlay_request_shutdown(void) {
    ship_fade_overlay[0x19] = 2;
}
