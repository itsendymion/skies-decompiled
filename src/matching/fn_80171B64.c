typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ResourceOffsetTable {
    u8 *base;
    u32 count;
    u32 *offsets;
} ResourceOffsetTable;

extern u8 menu_screen_table[];
extern ResourceOffsetTable *field_menu_sprites2;

extern void *sprite_file_find_group(ResourceOffsetTable *table, u32 index);
extern void field_menu_tint_icon_by_member(s8 selector, void *resource);

void character_screen_set_member_icon(s8 selector)
{
    void *resource;
    u8 *node = *(u8 **)(menu_screen_table + 0xAC);

    switch (selector) {
    case 0:
        resource = sprite_file_find_group(field_menu_sprites2, 0x2B);
        break;
    case 1:
        resource = sprite_file_find_group(field_menu_sprites2, 0x2C);
        break;
    case 2:
        resource = sprite_file_find_group(field_menu_sprites2, 0x2D);
        break;
    case 3:
        resource = sprite_file_find_group(field_menu_sprites2, 0x2E);
        break;
    case 4:
        resource = sprite_file_find_group(field_menu_sprites2, 0x2F);
        break;
    case 5:
        resource = sprite_file_find_group(field_menu_sprites2, 0x30);
        break;
    default:
        resource = sprite_file_find_group(field_menu_sprites2, 0x2B);
        break;
    }

    field_menu_tint_icon_by_member(selector, resource);
    *(void **)(*(u8 **)(*(u8 **)(node + 0x24) + 0x94) + 4) = resource;
}
