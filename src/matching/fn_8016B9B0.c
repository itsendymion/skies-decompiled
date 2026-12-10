extern unsigned char *altitude_panel_node;

/* Sets the slide panel's done flag (+0x01). */
void altitude_panel_set_done(unsigned char value) {
    unsigned char *state = altitude_panel_node;

    if (state != 0) {
        unsigned char *child = *(unsigned char **)(state + 0x24);
        child[1] = value;
    }
}
