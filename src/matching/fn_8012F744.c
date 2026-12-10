extern unsigned char *ship_party_panel;

/* Requests shutdown of the party slot panel task (state 2) when it exists. */
void ship_party_panel_request_shutdown(void) {
    unsigned char *state = ship_party_panel;

    if (state != 0) {
        state[0x19] = 2;
    }
}
