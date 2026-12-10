typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ResourceOffsetTable {
    u8 *base;
    u32 count;
    u32 *offsets;
} ResourceOffsetTable;

extern u8 menu_screen_table[];
extern u8 menu_page_records[];
extern u8 game_progress[];
extern u8 *field_menu_root;
extern ResourceOffsetTable *field_menu_sprites2;
extern const f32 lbl_8034AF30;
extern const f32 lbl_8034AF34;
extern const f32 lbl_8034AF38;
extern const f32 lbl_8034AF3C;
extern const f32 lbl_8034AF40;
extern const f32 lbl_8034AF44;
extern const f32 lbl_8034AF48;
extern const f32 lbl_8034AF4C;

extern s8 field_menu_count_set_bits(u32 value);
extern int inventory_query_page_count(s8 arg0, s8 arg1, int mode, s8 arg3);
extern void *sprite_file_find_group(ResourceOffsetTable *table, u32 index);
extern void field_sprite_group_queue(const void *source, int value,
                        f32 first, f32 second, f32 third);

/* Places markers 0x44/0x43 (mode 0) or 0x62/0x63 (mode 1) beside the selected
   entry. The entry data block starts 8 bytes into the payload, as in the
   equipment_page_draw_arrows/fn_8017E4E4 family. */
void selection_editor_place_markers(void)
{
    u8 *state;
    u8 *global;
    u8 *record;
    u8 *resource;
    u8 *table;
    f32 value;

    global = menu_screen_table;
    record = *(u8 **)(*(u8 **)(global + 0xDC) + 0x24) + 8;
    table = menu_page_records;
    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));

    switch (*(int *)(state + 0x6C)) {
    case 0:
        if (field_menu_count_set_bits(*(u32 *)(state + 0x1C)) > 1) {
            value = lbl_8034AF30 + *(f32 *)(record + 0x24) +
                    (f32)(*(int *)(state + 0x14) * 0x30);
            resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 0x44);
            *(f32 *)(resource + 0x14) = value;
            *(f32 *)(resource + 0x18) = lbl_8034AF34;
            field_sprite_group_queue(resource, 0, lbl_8034AF38, lbl_8034AF3C,
                        *(f32 *)(global + 0x354));

            value = lbl_8034AF40 + *(f32 *)(record + 0x24) +
                    (f32)(*(int *)(state + 0x14) * 0x30);
            resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 0x43);
            *(f32 *)(resource + 0x14) = value;
            *(f32 *)(resource + 0x18) = lbl_8034AF34;
            field_sprite_group_queue(resource, 0, lbl_8034AF38, lbl_8034AF3C,
                        *(f32 *)(global + 0x354));
        }
        break;

    case 1:
        if (inventory_query_page_count(game_progress[*(int *)(table + 0x7C) + 0x328],
                        *(int *)(state + 0x14), 0, *(int *)(state + 0x44)) > 1) {
            resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 0x62);
            *(f32 *)(resource + 0x14) = lbl_8034AF44 + *(f32 *)(record + 0x24);
            *(f32 *)(resource + 0x18) = lbl_8034AF48 + *(f32 *)(record + 0x28);
            field_sprite_group_queue(resource, 0, lbl_8034AF38, lbl_8034AF3C,
                        *(f32 *)(global + 0x358));

            resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 0x63);
            *(f32 *)(resource + 0x14) = lbl_8034AF4C + *(f32 *)(record + 0x24);
            *(f32 *)(resource + 0x18) = lbl_8034AF48 + *(f32 *)(record + 0x28);
            field_sprite_group_queue(resource, 0, lbl_8034AF38, lbl_8034AF3C,
                        *(f32 *)(global + 0x358));
        }
        break;
    }
}
