typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ResourceOffsetTable {
    u8 *base;
    u32 count;
    u32 *offsets;
} ResourceOffsetTable;

extern u8 menu_screen_table[];
extern u8 game_progress[];
extern ResourceOffsetTable *field_menu_sprites2;

extern void *sprite_file_find_group(ResourceOffsetTable *table, u32 index);
extern void field_menu_tint_icon_by_member(s8 selector, void *resource);

void party_status_give_member_icons(void)
{
    void *resource;
    u8 *node;
    int selector;
    int i;

    for (i = 0; i < *(s8 *)(menu_screen_table + 0x0C); i++) {
        node = *(u8 **)(menu_screen_table + 0x30 + i * 0x14);
        selector = *(s8 *)(game_progress + 0x328 + i);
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
}
