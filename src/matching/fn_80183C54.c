typedef unsigned char u8;
typedef float f32;

typedef struct ResourceOffsetTable {
    u8 *base;
    unsigned int count;
    unsigned int *offsets;
} ResourceOffsetTable;

extern u8 menu_screen_table[];
extern u8 *field_menu_root;
extern ResourceOffsetTable *field_menu_sprites2;

extern const f32 lbl_8034B1E8;
extern const f32 lbl_8034B1EC;
extern const f32 lbl_8034B1F0;
extern const f32 lbl_8034B1F4;
extern const f32 lbl_8034B1F8;

extern void *sprite_file_find_group(ResourceOffsetTable *table, unsigned int index);
extern void field_sprite_group_queue(const void *source, int value,
                        f32 first, f32 second, f32 third);

void party_status_place_state_markers(void)
{
    u8 *data;
    u8 *global;
    u8 *resource;
    int state;

    global = menu_screen_table;
    state = *(int *)(*(u8 **)(*(u8 **)(field_menu_root + 0x24)) + 0x44);

    switch (state) {
    case 0:
        data = *(u8 **)(*(u8 **)(global + 0x28) + 0x24) + 8;
        break;
    case 1:
        data = *(u8 **)(*(u8 **)(global + 0x2C) + 0x24) + 8;
        break;
    case 2:
        data = *(u8 **)(*(u8 **)(global + 0x30) + 0x24) + 8;
        break;
    case 3:
        data = *(u8 **)(*(u8 **)(global + 0x34) + 0x24) + 8;
        break;
    case 4:
        data = *(u8 **)(*(u8 **)(global + 0x38) + 0x24) + 8;
        break;
    }

    resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 98);
    *(f32 *)(resource + 0x14) = lbl_8034B1E8 + *(f32 *)(data + 0x24);
    *(f32 *)(resource + 0x18) = lbl_8034B1EC + *(f32 *)(data + 0x28);
    field_sprite_group_queue(resource, 0, lbl_8034B1F0, lbl_8034B1F4,
                *(f32 *)(global + 0x350));

    resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 99);
    *(f32 *)(resource + 0x14) = lbl_8034B1F8 + *(f32 *)(data + 0x24);
    *(f32 *)(resource + 0x18) = lbl_8034B1EC + *(f32 *)(data + 0x28);
    field_sprite_group_queue(resource, 0, lbl_8034B1F0, lbl_8034B1F4,
                *(f32 *)(global + 0x350));
}
