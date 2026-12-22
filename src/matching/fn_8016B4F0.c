typedef unsigned int u32;

extern unsigned char *altitude_panel_node;
extern unsigned char sky_hud_sprite_data[];
extern void *arena_allocate_tracked(u32 size);

void altitude_panel_sprite_groups(void) {
    unsigned char *base = sky_hud_sprite_data;
    signed char kind;

    *(void **)(altitude_panel_node + 0x28) = arena_allocate_tracked(0x0C);
    kind = *(signed char *)(*(unsigned char **)(altitude_panel_node + 0x24));

    switch (kind) {
    case 0:
        *(void **)(*(unsigned char **)(altitude_panel_node + 0x28) + 0x00) = base + 0x2C0;
        *(void **)(*(unsigned char **)(altitude_panel_node + 0x28) + 0x04) = base + 0x310;
        *(void **)(*(unsigned char **)(altitude_panel_node + 0x28) + 0x08) = base + 0x360;
        break;
    case 1:
        *(void **)(*(unsigned char **)(altitude_panel_node + 0x28) + 0x00) = base + 0x9D4;
        *(void **)(*(unsigned char **)(altitude_panel_node + 0x28) + 0x04) = base + 0xA24;
        *(void **)(*(unsigned char **)(altitude_panel_node + 0x28) + 0x08) = base + 0xA74;
        break;
    case 2:
        *(void **)(*(unsigned char **)(altitude_panel_node + 0x28) + 0x00) = base + 0x173C;
        *(void **)(*(unsigned char **)(altitude_panel_node + 0x28) + 0x04) = base + 0x178C;
        *(void **)(*(unsigned char **)(altitude_panel_node + 0x28) + 0x08) = base + 0x17DC;
        break;
    case 3:
        *(void **)(*(unsigned char **)(altitude_panel_node + 0x28) + 0x00) = base + 0x1C68;
        *(void **)(*(unsigned char **)(altitude_panel_node + 0x28) + 0x04) = base + 0x1CB8;
        *(void **)(*(unsigned char **)(altitude_panel_node + 0x28) + 0x08) = base + 0x1D08;
        break;
    }
}
