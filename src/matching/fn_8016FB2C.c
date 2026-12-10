typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ResourceOffsetTable {
    u8 *base;
    u32 count;
    u32 *offsets;
} ResourceOffsetTable;

typedef struct Member {
    u8 unknown00[0x44];
    s32 page;
} Member;

typedef struct Party {
    u8 unknown00[0x24];
    Member **members;
} Party;

typedef struct Config {
    u8 unknown00[0x7C];
    s32 slot;
} Config;

extern u8 menu_screen_table[];
extern Config menu_page_records;
extern Party *field_menu_root;
extern ResourceOffsetTable *field_menu_sprites2;
extern const f32 lbl_8034AD90;
extern const f32 lbl_8034AD94;
extern const f32 lbl_8034AD98;
extern const f32 lbl_8034AD9C;
extern const f32 lbl_8034ADA0;

extern void *sprite_file_find_group(ResourceOffsetTable *table, u32 index);
extern void field_sprite_group_queue(const void *source, u32 value,
                        f32 first, f32 second, f32 third);

/* Places the card-position resources: 0x45/0x46 at the selected slot's
   position when more than one slot is active, then 0x62/0x63 at the
   position chosen by the leading member's page. */
void character_screen_place_cursors(void)
{
    u8 *data;
    u8 *resource;
    u8 *slot;
    Config *config;
    Member *member;
    u8 *global;

    config = &menu_page_records;
    member = field_menu_root->members[0];
    global = menu_screen_table;
    if (*(s8 *)(global + 0xC) > 1) {
        slot = global + config->slot * 4;
        slot = *(u8 **)(slot + 0x10);
        slot = *(u8 **)(slot + 0x24);
        data = slot + 8;
        resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 0x45);
        *(f32 *)(resource + 0x14) = lbl_8034AD90 + *(f32 *)(data + 0x24);
        *(f32 *)(resource + 0x18) = lbl_8034AD94 + *(f32 *)(data + 0x28);
        field_sprite_group_queue(resource, 0, lbl_8034AD98, lbl_8034AD9C,
                    *(f32 *)(global + 0x34C));
        resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 0x46);
        *(f32 *)(resource + 0x14) = lbl_8034ADA0 + *(f32 *)(data + 0x24);
        *(f32 *)(resource + 0x18) = lbl_8034AD94 + *(f32 *)(data + 0x28);
        field_sprite_group_queue(resource, 0, lbl_8034AD98, lbl_8034AD9C,
                    *(f32 *)(global + 0x34C));
    }
    /* Pages outside 0..2 keep data from the slot branch (unset if it was skipped). */
    switch (member->page) {
    case 0:
        data = *(u8 **)(*(u8 **)(menu_screen_table + 0x9C) + 0x24) + 8;
        break;
    case 1:
        data = *(u8 **)(*(u8 **)(menu_screen_table + 0xAC) + 0x24) + 8;
        break;
    case 2:
        data = *(u8 **)(*(u8 **)(menu_screen_table + 0xC0) + 0x24) + 8;
        break;
    }
    resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 0x62);
    *(f32 *)(resource + 0x14) = lbl_8034AD90 + *(f32 *)(data + 0x24);
    *(f32 *)(resource + 0x18) = lbl_8034AD94 + *(f32 *)(data + 0x28);
    field_sprite_group_queue(resource, 0, lbl_8034AD98, lbl_8034AD9C,
                *(f32 *)(global + 0x350));
    resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 0x63);
    *(f32 *)(resource + 0x14) = lbl_8034ADA0 + *(f32 *)(data + 0x24);
    *(f32 *)(resource + 0x18) = lbl_8034AD94 + *(f32 *)(data + 0x28);
    field_sprite_group_queue(resource, 0, lbl_8034AD98, lbl_8034AD9C,
                *(f32 *)(global + 0x350));
}
