extern unsigned char *altitude_panel_node;
extern const float lbl_8034ABDC;

/*
 * Sets the slide panel's target (+0x20); variant 3 subtracts 75.0
 * (lbl_8034ABDC).
 */
void altitude_panel_set_target(float value) {
    unsigned char *state = altitude_panel_node;

    if (state != 0) {
        unsigned char *child = *(unsigned char **)(state + 0x24);
        int tag = child[0];

        if (tag == 3) {
            value -= lbl_8034ABDC;
        }

        *(float *)(child + 0x20) = value;
    }
}
