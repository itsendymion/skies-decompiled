extern unsigned char *camera_angle_panel_node;
extern void *task_layer4;

extern void camera_angle_panel_task(void);
extern void camera_angle_panel_reset_record(void);
extern void *arena_allocate_tracked(unsigned int size);
extern unsigned char *task_set_task(void *owner, void (*callback)(void));

/*
 * Creates the camera-angle panel task camera_angle_panel_node with a 0x50-byte
 * record, resets it (camera_angle_panel_reset_record) and, for variants 0..3, sets both
 * integer approach channels' thresholds and limits.
 */
void camera_angle_panel_create_task(signed char value) {
    int checked;

    camera_angle_panel_node = task_set_task(task_layer4, camera_angle_panel_task);
    /* Retail stores into the task before its null check. */
    *(void **)(camera_angle_panel_node + 0x24) = arena_allocate_tracked(0x50);
    camera_angle_panel_reset_record();

    if (camera_angle_panel_node != 0) {
        unsigned char *child = *(unsigned char **)(camera_angle_panel_node + 0x24);
        child[1] = 1;
    }

    if (camera_angle_panel_node != 0) {
        unsigned char *child = *(unsigned char **)(camera_angle_panel_node + 0x24);
        child[0] = value;
    }

    checked = value;
    switch (checked) {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    default:
        return;
    }

    if (camera_angle_panel_node != 0) {
        unsigned int *child = *(unsigned int **)(camera_angle_panel_node + 0x24);
        child[9] = 0;
    }

    if (camera_angle_panel_node != 0) {
        unsigned int *child = *(unsigned int **)(camera_angle_panel_node + 0x24);
        child[8] = 0;
    }

    if (camera_angle_panel_node != 0) {
        unsigned int *child = *(unsigned int **)(camera_angle_panel_node + 0x24);
        /* Channel 1 (+0x20..+0x34): threshold 50, limit 360. */
        child[0xc] = 0x168;
    }

    if (camera_angle_panel_node != 0) {
        unsigned int *child = *(unsigned int **)(camera_angle_panel_node + 0x24);
        child[0xa] = 0x32;
    }

    if (camera_angle_panel_node != 0) {
        unsigned int *child = *(unsigned int **)(camera_angle_panel_node + 0x24);
        child[0xf] = 0;
    }

    if (camera_angle_panel_node != 0) {
        unsigned int *child = *(unsigned int **)(camera_angle_panel_node + 0x24);
        child[0xe] = 0;
    }

    if (camera_angle_panel_node != 0) {
        unsigned int *child = *(unsigned int **)(camera_angle_panel_node + 0x24);
        /* Channel 2 (+0x38..+0x4C): threshold 75, limit 700. */
        child[0x12] = 0x2bc;
    }

    if (camera_angle_panel_node != 0) {
        unsigned int *child = *(unsigned int **)(camera_angle_panel_node + 0x24);
        child[0x10] = 0x4b;
    }
}
