typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ResourceOffsetTable {
    u8 *base;
    u32 count;
    u32 *offsets;
} ResourceOffsetTable;

extern u8 menu_screen_table[];
extern u8 *field_menu_root;
extern ResourceOffsetTable *field_menu_sprites2;

extern const f32 lbl_8034B0A8;
extern const f32 lbl_8034B0AC;
extern const f32 lbl_8034B0B0;
extern const f32 lbl_8034B0B4;
extern const f32 lbl_8034B0B8;
extern const f32 lbl_8034B0BC;

extern void *sprite_file_find_group(ResourceOffsetTable *table, u32 index);
extern void field_sprite_group_queue(const void *source, u32 value,
                        f32 first, f32 second, f32 third);

void two_tab_list_draw_arrows(void)
{
    u8 *data;
    u8 *global;
    u8 *resource;
    f32 offset;
    f32 y;
    int mode;

    mode = *(int *)(*(u8 **)(*(u8 **)(field_menu_root + 0x24)) + 0x24);
    global = menu_screen_table;
    switch (mode) {
    case 0:
        offset = lbl_8034B0A8;
        data = *(u8 **)(*(u8 **)(global + 0x1F8) + 0x24) + 8;
        break;
    case 1:
        offset = lbl_8034B0A8;
        data = *(u8 **)(*(u8 **)(global + 0x20C) + 0x24) + 8;
        break;
    }

    resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 0x62);
    *(f32 *)(resource + 0x14) = lbl_8034B0AC + *(f32 *)(data + 4);
    y = lbl_8034B0B0 + *(f32 *)(data + 8);
    *(f32 *)(resource + 0x18) = y + offset;
    field_sprite_group_queue(resource, 0, lbl_8034B0B4, lbl_8034B0B8,
                *(f32 *)(global + 0x350));

    resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 0x63);
    *(f32 *)(resource + 0x14) = lbl_8034B0BC + *(f32 *)(data + 4);
    y = lbl_8034B0B0 + *(f32 *)(data + 8);
    *(f32 *)(resource + 0x18) = y + offset;
    field_sprite_group_queue(resource, 0, lbl_8034B0B4, lbl_8034B0B8,
                *(f32 *)(global + 0x350));
}
