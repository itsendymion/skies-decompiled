extern unsigned char *camera_angle_panel_node;

/* Sets the camera-angle panel's channel 1 target (+0x20). */
void camera_angle_panel_set_first_target(unsigned int value) {
    unsigned char *state = camera_angle_panel_node;

    if (state != 0) {
        unsigned int *child = *(unsigned int **)(state + 0x24);
        child[8] = value;
    }
}
