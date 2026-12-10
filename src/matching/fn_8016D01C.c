extern unsigned char *sailing_panel_node;

/* Requests close of the title panel task (state 2). */
void sailing_panel_request_close(void) {
    unsigned char *state = sailing_panel_node;

    if (state != 0) {
        state[0x19] = 2;
    }
}
