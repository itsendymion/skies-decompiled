extern unsigned char *camera_angle_panel_node;
extern float lbl_8034AC04;

/*
 * Resets the camera-angle panel record: zeroes +0x04/+0x08 and both
 * approach channels (+0x20..+0x4C), then sets kind and queued kind to 10
 * (idle in camera_angle_panel_step).
 */
void camera_angle_panel_reset_record(void) {
    if (camera_angle_panel_node != 0) {
        float value = lbl_8034AC04;
        *(float *)(*(unsigned char **)(camera_angle_panel_node + 0x24) + 4) = value;
        *(float *)(*(unsigned char **)(camera_angle_panel_node + 0x24) + 8) = value;
    }

    if (camera_angle_panel_node != 0) {
        unsigned int *child = *(unsigned int **)(camera_angle_panel_node + 0x24);
        child[9] = 0;
    }

    if (camera_angle_panel_node != 0) {
        unsigned int *child = *(unsigned int **)(camera_angle_panel_node + 0x24);
        child[0xa] = 0;
    }

    if (camera_angle_panel_node != 0) {
        unsigned int *child = *(unsigned int **)(camera_angle_panel_node + 0x24);
        child[0xb] = 0;
    }

    if (camera_angle_panel_node != 0) {
        unsigned int *child = *(unsigned int **)(camera_angle_panel_node + 0x24);
        child[0xc] = 0;
    }

    if (camera_angle_panel_node != 0) {
        unsigned int *child = *(unsigned int **)(camera_angle_panel_node + 0x24);
        child[0xd] = 0;
    }

    if (camera_angle_panel_node != 0) {
        unsigned int *child = *(unsigned int **)(camera_angle_panel_node + 0x24);
        child[8] = 0;
    }

    if (camera_angle_panel_node != 0) {
        unsigned int *child = *(unsigned int **)(camera_angle_panel_node + 0x24);
        child[0xf] = 0;
    }

    if (camera_angle_panel_node != 0) {
        unsigned int *child = *(unsigned int **)(camera_angle_panel_node + 0x24);
        child[0x10] = 0;
    }

    if (camera_angle_panel_node != 0) {
        unsigned int *child = *(unsigned int **)(camera_angle_panel_node + 0x24);
        child[0x11] = 0;
    }

    if (camera_angle_panel_node != 0) {
        unsigned int *child = *(unsigned int **)(camera_angle_panel_node + 0x24);
        child[0x12] = 0;
    }

    if (camera_angle_panel_node != 0) {
        unsigned int *child = *(unsigned int **)(camera_angle_panel_node + 0x24);
        child[0x13] = 0;
    }

    if (camera_angle_panel_node != 0) {
        unsigned int *child = *(unsigned int **)(camera_angle_panel_node + 0x24);
        child[0xe] = 0;
    }

    {
        /* Retail omits the null check for these two byte stores. */
        (*(unsigned char **)(camera_angle_panel_node + 0x24))[3] = 0xa;
        (*(unsigned char **)(camera_angle_panel_node + 0x24))[2] = 0xa;
    }
}
