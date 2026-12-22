extern unsigned char *camera_angle_panel_node;
extern void *arena_allocate_tracked(unsigned int size);

extern unsigned char camera_panel0_group0[];
extern unsigned char camera_panel0_group1[];
extern unsigned char camera_panel0_group2[];
extern unsigned char camera_panel0_group3[];
extern unsigned char camera_panel0_group4[];
extern unsigned char camera_panel1_group0[];
extern unsigned char camera_panel1_group1[];
extern unsigned char camera_panel1_group2[];
extern unsigned char camera_panel1_group3[];
extern unsigned char camera_panel1_group4[];
extern unsigned char camera_panel2_group0[];
extern unsigned char camera_panel2_group1[];
extern unsigned char camera_panel2_group2[];
extern unsigned char camera_panel2_group3[];
extern unsigned char camera_panel2_group4[];
extern unsigned char camera_panel3_group0[];
extern unsigned char camera_panel3_group1[];
extern unsigned char camera_panel3_group2[];
extern unsigned char camera_panel3_group3[];
extern unsigned char camera_panel3_group4[];

void camera_angle_panel_sprite_groups(void) {
    *(void **)(camera_angle_panel_node + 0x28) = arena_allocate_tracked(0x14);

    switch ((signed char)(*(unsigned char **)(camera_angle_panel_node + 0x24))[0]) {
    case 0:
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x00) = camera_panel0_group0;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x04) = camera_panel0_group1;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x08) = camera_panel0_group2;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x0C) = camera_panel0_group3;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x10) = camera_panel0_group4;
        break;
    case 1:
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x00) = camera_panel1_group0;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x04) = camera_panel1_group1;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x08) = camera_panel1_group2;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x0C) = camera_panel1_group3;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x10) = camera_panel1_group4;
        break;
    case 2:
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x00) = camera_panel2_group0;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x04) = camera_panel2_group1;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x08) = camera_panel2_group2;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x0C) = camera_panel2_group3;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x10) = camera_panel2_group4;
        break;
    case 3:
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x00) = camera_panel3_group0;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x04) = camera_panel3_group1;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x08) = camera_panel3_group2;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x0C) = camera_panel3_group3;
        *(void **)(*(unsigned char **)(camera_angle_panel_node + 0x28) + 0x10) = camera_panel3_group4;
        break;
    default:
        break;
    }
}
