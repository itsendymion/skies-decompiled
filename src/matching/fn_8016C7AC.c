extern unsigned char *camera_angle_panel_node;

/* Sets the camera-angle panel's channel 1 current (+0x24) and target (+0x20). */
void camera_angle_panel_set_first_channel(unsigned int x, unsigned int y) {
    unsigned char *state = camera_angle_panel_node;

    if (state != 0) {
        unsigned int *child = *(unsigned int **)(state + 0x24);
        child[9] = x;
    }

    state = camera_angle_panel_node;
    if (state != 0) {
        unsigned int *child = *(unsigned int **)(state + 0x24);
        child[8] = y;
    }
}
