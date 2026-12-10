extern unsigned char *sailing_panel_node;

/* Sets the title panel's step kind (+0x02). */
void sailing_panel_set_step_kind(unsigned char value) {
    unsigned char *state = sailing_panel_node;

    if (state != 0) {
        unsigned char *child = *(unsigned char **)(state + 0x24);
        child[2] = value;
    }
}
