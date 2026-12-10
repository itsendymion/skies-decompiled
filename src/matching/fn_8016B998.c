extern unsigned char *altitude_panel_node;

/* Sets the slide panel's step kind (+0x02, dispatched by sailing_panel_slide_step). */
void altitude_panel_set_step_kind(unsigned char value) {
    unsigned char *state = altitude_panel_node;

    if (state != 0) {
        unsigned char *child = *(unsigned char **)(state + 0x24);
        child[2] = value;
    }
}
