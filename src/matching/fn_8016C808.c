extern unsigned char *camera_angle_panel_node;

/*
 * Sets the camera-angle panel's step kind: kind 9 is queued in +0x03
 * (taken when camera_angle_panel_step is idle), any other kind goes to +0x02.
 */
void camera_angle_panel_set_step_kind(signed char value) {
    unsigned char *state = camera_angle_panel_node;
    signed char checked = value;

    if (state == 0) {
        return;
    }

    if (checked == 9) {
        unsigned char *child = *(unsigned char **)(state + 0x24);
        child[3] = value;
        return;
    }

    if (checked == 10) {
        /* Dead: checked is always 10 here, so the default store runs. */
        switch (checked) {
        case 2:
        case 3:
        case 6:
            return;
        default:
        {
            unsigned char *child = *(unsigned char **)(state + 0x24);
            child[2] = value;
            return;
        }
        }
    }

    {
        unsigned char *child = *(unsigned char **)(state + 0x24);
        child[2] = value;
    }
}
