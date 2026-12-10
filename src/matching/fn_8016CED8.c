typedef unsigned char u8;

extern u8 *sailing_panel_node;

extern int sailing_panel_step(void);
extern void *arena_allocate_tracked(unsigned int size);

extern u8 lbl_802E7D5C[];
extern u8 sailing_panel_speed_gauge[];
extern u8 lbl_802E83E0[];
extern u8 lbl_802E8464[];
extern u8 lbl_802E84E8[];

void sailing_panel_task(u8 *self) {
    switch (self[0x19]) {
    case 0:
    case 0xFE:
        *(void **)(sailing_panel_node + 0x28) = arena_allocate_tracked(0x14);

        switch ((signed char)(*(u8 **)(sailing_panel_node + 0x24))[0]) {
        case 0:
            break;
        case 1:
            *(void **)(*(u8 **)(sailing_panel_node + 0x28) + 0x00) = lbl_802E7D5C;
            *(void **)(*(u8 **)(sailing_panel_node + 0x28) + 0x04) = sailing_panel_speed_gauge;
            *(void **)(*(u8 **)(sailing_panel_node + 0x28) + 0x08) = lbl_802E83E0;
            *(void **)(*(u8 **)(sailing_panel_node + 0x28) + 0x0C) = lbl_802E8464;
            *(void **)(*(u8 **)(sailing_panel_node + 0x28) + 0x10) = lbl_802E84E8;
            break;
        case 2:
            break;
        case 3:
            break;
        default:
            break;
        }

        self[0x19] = 1;
        break;
    case 1:
        if (sailing_panel_step() == 0) {
            self[0x19] = 2;
        }
        break;
    case 2:
        self[0x19] = 0xFF;
        break;
    case 0xFF:
        self[0x18] |= 0x40;
        if (sailing_panel_node != 0) {
            sailing_panel_node = 0;
        }
        break;
    }
}
