extern unsigned char *camera_angle_panel_node;
extern void *arena_allocate_tracked(unsigned int size);

extern unsigned char lbl_802E725C[];
extern unsigned char lbl_802E72AC[];
extern unsigned char lbl_802E72FC[];
extern unsigned char lbl_802E734C[];
extern unsigned char lbl_802E739C[];
extern unsigned char lbl_802E7970[];
extern unsigned char lbl_802E79C0[];
extern unsigned char lbl_802E7A10[];
extern unsigned char lbl_802E7A60[];
extern unsigned char lbl_802E7AB0[];
extern unsigned char lbl_802E863C[];
extern unsigned char lbl_802E868C[];
extern unsigned char lbl_802E86DC[];
extern unsigned char lbl_802E872C[];
extern unsigned char lbl_802E877C[];
extern unsigned char lbl_802E8ACC[];
extern unsigned char lbl_802E8B1C[];
extern unsigned char lbl_802E8B6C[];
extern unsigned char lbl_802E8BBC[];
extern unsigned char lbl_802E8C0C[];

void camera_angle_panel_sprite_groups(void) {
    *(void **)(camera_angle_panel_node + 0x28) = arena_allocate_tracked(0x14);

    switch ((signed char)(*(unsigned char **)(camera_angle_panel_node + 0x24))[0]) {
    case 0:
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x00) = lbl_802E725C;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x04) = lbl_802E72AC;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x08) = lbl_802E72FC;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x0C) = lbl_802E734C;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x10) = lbl_802E739C;
        break;
    case 1:
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x00) = lbl_802E7970;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x04) = lbl_802E79C0;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x08) = lbl_802E7A10;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x0C) = lbl_802E7A60;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x10) = lbl_802E7AB0;
        break;
    case 2:
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x00) = lbl_802E863C;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x04) = lbl_802E868C;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x08) = lbl_802E86DC;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x0C) = lbl_802E872C;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x10) = lbl_802E877C;
        break;
    case 3:
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x00) = lbl_802E8ACC;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x04) = lbl_802E8B1C;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x08) = lbl_802E8B6C;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x0C) = lbl_802E8BBC;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x10) = lbl_802E8C0C;
        break;
    default:
        break;
    }
}
