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
extern const f32 lbl_8034B108;
extern const f32 lbl_8034B10C;
extern const f32 lbl_8034B110;
extern const f32 lbl_8034B114;
extern const f32 lbl_8034B118;
extern const f32 lbl_8034B11C;

extern void *sprite_file_find_group(ResourceOffsetTable *table, u32 index);
extern void field_sprite_group_queue(const void *source, int value,
                        f32 first, f32 second, f32 third);

void transition_screen_place_page_markers(void)
{
    u8 *state;
    u8 *record;
    u8 *resource;
    u8 *global;
    f32 value;
    f32 position;

    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));
    global = menu_screen_table;
    switch (*(int *)(state + 0x24)) {
    case 0:
        value = lbl_8034B108;
        record = *(u8 **)(*(u8 **)(global + 0x1F8) + 0x24) + 8;
        break;
    case 1:
        value = lbl_8034B108;
        record = *(u8 **)(*(u8 **)(global + 0x20C) + 0x24) + 8;
        break;
    }

    resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 0x62);
    *(f32 *)(resource + 0x14) = lbl_8034B10C + *(f32 *)(record + 0x24);
    position = lbl_8034B110 + *(f32 *)(record + 0x28);
    *(f32 *)(resource + 0x18) = position + value;
    field_sprite_group_queue(resource, 0, lbl_8034B114, lbl_8034B118,
                *(f32 *)(global + 0x350));

    resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 0x63);
    *(f32 *)(resource + 0x14) = lbl_8034B11C + *(f32 *)(record + 0x24);
    position = lbl_8034B110 + *(f32 *)(record + 0x28);
    *(f32 *)(resource + 0x18) = position + value;
    field_sprite_group_queue(resource, 0, lbl_8034B114, lbl_8034B118,
                *(f32 *)(global + 0x350));
}
