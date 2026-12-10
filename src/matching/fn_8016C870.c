extern unsigned char *camera_angle_panel_node;

/* Sets the camera-angle panel's flag byte (+0x01). */
void camera_angle_panel_set_done(unsigned char value) {
    unsigned char *state = camera_angle_panel_node;

    if (state != 0) {
        unsigned char *child = *(unsigned char **)(state + 0x24);
        child[1] = value;
    }
}
