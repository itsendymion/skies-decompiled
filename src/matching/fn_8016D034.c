typedef unsigned char u8;

extern void *task_layer4;
extern u8 *sailing_panel_node;
extern const float lbl_8034AC38;
extern float lbl_8034AC48;
extern const float lbl_8034AC70;

extern void sailing_panel_task(void);
extern void *task_set_task(void *arg0, void (*arg1)(void));
extern void *arena_allocate_tracked(unsigned int size);

void sailing_panel_create_task(signed char value) {
    sailing_panel_node = task_set_task(task_layer4, sailing_panel_task);
    *(void **)(sailing_panel_node + 0x24) = arena_allocate_tracked(0x38);

    if (sailing_panel_node != 0) {
        float initial = lbl_8034AC38;

        *(float *)(*(u8 **)(sailing_panel_node + 0x24) + 0x04) = initial;
        *(float *)(*(u8 **)(sailing_panel_node + 0x24) + 0x08) = initial;
    }

    if (sailing_panel_node != 0) {
        (*(u8 **)(sailing_panel_node + 0x24))[1] = 1;
    }

    if (sailing_panel_node != 0) {
        (*(u8 **)(sailing_panel_node + 0x24))[0] = value;
    }

    switch (value) {
    case 0:
        break;
    case 1:
        {
            const float finalValue = lbl_8034AC70;
            const float modeValue = lbl_8034AC48;

            *(float *)(*(u8 **)(sailing_panel_node + 0x24) + 0x30) = modeValue;
            *(float *)(*(u8 **)(sailing_panel_node + 0x24) + 0x2C) = modeValue;
            *(float *)(*(u8 **)(sailing_panel_node + 0x24) + 0x34) = finalValue;
        }
        break;
    case 2:
        break;
    default:
        break;
    }
}
