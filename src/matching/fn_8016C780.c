extern unsigned char *camera_angle_panel_node;

/* Sets the camera-angle panel's channel 2 current (+0x3C) and target (+0x38). */
void camera_angle_panel_set_second_channel(unsigned int x, unsigned int y) {
    unsigned char *state = camera_angle_panel_node;

    if (state != 0) {
        unsigned int *child = *(unsigned int **)(state + 0x24);
        child[0xf] = x;
    }

    state = camera_angle_panel_node;
    if (state != 0) {
        unsigned int *child = *(unsigned int **)(state + 0x24);
        child[0xe] = y;
    }
}
