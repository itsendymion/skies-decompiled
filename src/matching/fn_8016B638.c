extern unsigned char *altitude_panel_node;
extern void *task_layer4;

extern const float lbl_8034ABB4;
extern const float lbl_8034ABDC;
extern const float lbl_8034ABE0;
extern const float lbl_8034ABE4;
extern const float lbl_8034ABE8;
extern const float lbl_8034ABEC;
extern const float lbl_8034ABF0;
extern const float lbl_8034ABF4;
extern const float lbl_8034ABF8;
extern const float lbl_8034ABFC;

extern void altitude_panel_task_step(void);
extern void *arena_allocate_tracked(unsigned int size);
extern unsigned char *task_set_task(void *owner, void (*callback)(void));

/*
 * Creates the slide (altitude) panel task altitude_panel_node with a zero-filled
 * 0x48-byte record, then sets the spring parameters for the variant
 * (0..2 or 3) chosen by sailing_panels_create_for_ship.
 */
void altitude_panel_create_task(signed char value) {
    int checked;

    altitude_panel_node = task_set_task(task_layer4, altitude_panel_task_step);
    /* Retail stores into the task before its null check. */
    *(void **)(altitude_panel_node + 0x24) = arena_allocate_tracked(0x48);

    if (altitude_panel_node != 0) {
        *(float *)(*(unsigned char **)(altitude_panel_node + 0x24) + 0x04) = lbl_8034ABB4;
        *(float *)(*(unsigned char **)(altitude_panel_node + 0x24) + 0x08) = lbl_8034ABB4;
    }

    if (altitude_panel_node != 0) {
        unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
        *(float *)(child + 0x24) = lbl_8034ABB4;
    }

    if (altitude_panel_node != 0) {
        unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
        *(float *)(child + 0x28) = lbl_8034ABB4;
    }

    if (altitude_panel_node != 0) {
        unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
        *(float *)(child + 0x2C) = lbl_8034ABB4;
    }

    if (altitude_panel_node != 0) {
        unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
        *(float *)(child + 0x30) = lbl_8034ABB4;
    }

    if (altitude_panel_node != 0) {
        unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
        *(float *)(child + 0x34) = lbl_8034ABB4;
    }

    if (altitude_panel_node != 0) {
        unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
        *(float *)(child + 0x38) = lbl_8034ABB4;
    }

    if (altitude_panel_node != 0) {
        unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
        *(float *)(child + 0x3C) = lbl_8034ABB4;
    }

    if (altitude_panel_node != 0) {
        unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
        *(float *)(child + 0x40) = lbl_8034ABB4;
    }

    if (altitude_panel_node != 0) {
        unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
        *(float *)(child + 0x44) = lbl_8034ABB4;
    }

    {
        /* Target +0x20: the variant byte is still 0 here (zero-filled record), so the -75 never applies. */
        float field_20 = lbl_8034ABB4;

        if (altitude_panel_node != 0) {
            unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
            int tag = child[0];

            if (tag == 3) {
                field_20 -= lbl_8034ABDC;
            }

            *(float *)(child + 0x20) = field_20;
        }
    }

    if (altitude_panel_node != 0) {
        unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
        child[1] = 1;
    }

    if (altitude_panel_node != 0) {
        unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
        child[0] = value;
    }

    checked = value;
    switch (checked) {
    /* Record: +0x20 target, +0x24 height, +0x28 span, +0x30 current, +0x34 minimum, +0x38 threshold, +0x40 limit. */
    case 0:
    case 1:
    case 2:
        if (altitude_panel_node != 0) {
            unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
            *(float *)(child + 0x30) = lbl_8034ABB4;
            *(float *)(child + 0x20) = lbl_8034ABB4;
        }

        if (altitude_panel_node != 0) {
            unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
            *(float *)(child + 0x38) = lbl_8034ABE0;
        }

        if (altitude_panel_node != 0) {
            unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
            *(float *)(child + 0x40) = lbl_8034ABE4;
        }

        if (altitude_panel_node != 0) {
            unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
            *(float *)(child + 0x24) = lbl_8034ABDC;
        }

        if (altitude_panel_node != 0) {
            unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
            *(float *)(child + 0x28) = lbl_8034ABE8;
        }

        if (altitude_panel_node != 0) {
            unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
            *(float *)(child + 0x2C) = lbl_8034ABE8;
        }

        if (altitude_panel_node != 0) {
            unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
            *(float *)(child + 0x34) = lbl_8034ABEC;
        }
        break;
    /* Variant 3: larger scale (162.5/325/400, minimum -325). */
    case 3:
        if (altitude_panel_node != 0) {
            unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
            *(float *)(child + 0x30) = lbl_8034ABB4;
            *(float *)(child + 0x20) = lbl_8034ABB4;
        }

        if (altitude_panel_node != 0) {
            unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
            *(float *)(child + 0x38) = lbl_8034ABE0;
        }

        if (altitude_panel_node != 0) {
            unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
            *(float *)(child + 0x40) = lbl_8034ABE4;
        }

        if (altitude_panel_node != 0) {
            unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
            *(float *)(child + 0x24) = lbl_8034ABF0;
        }

        if (altitude_panel_node != 0) {
            unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
            *(float *)(child + 0x28) = lbl_8034ABF4;
        }

        if (altitude_panel_node != 0) {
            unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
            *(float *)(child + 0x2C) = lbl_8034ABF8;
        }

        if (altitude_panel_node != 0) {
            unsigned char *child = *(unsigned char **)(altitude_panel_node + 0x24);
            *(float *)(child + 0x34) = lbl_8034ABFC;
        }
        break;
    default:
        break;
    }
}
