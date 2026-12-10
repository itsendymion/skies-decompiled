extern unsigned char *camera_angle_panel_node;

/*
 * Requests close of the camera-angle panel task: state 2 makes
 * camera_angle_panel_task retire it.
 */
void camera_angle_panel_request_close(void) {
    unsigned char *state = camera_angle_panel_node;

    if (state != 0) {
        state[0x19] = 2;
    }
}
