typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ResourceOffsetTable {
    u8 *base;
    u32 count;
    u32 *offsets;
} ResourceOffsetTable;

extern u8 *menu_screen_table[];
extern u8 menu_page_records[];
extern u8 *field_menu_root;
extern ResourceOffsetTable *field_menu_sprites2;

extern const float lbl_8034B150;
extern const float lbl_8034B154;
extern const float lbl_8034B158;
extern const float lbl_8034B15C;
extern const float lbl_8034B160;
extern const float lbl_8034B164;
extern const float lbl_8034B168;
extern const float lbl_8034B170;
extern const float lbl_8034B16C;

extern void *sprite_file_find_group(ResourceOffsetTable *table, u32 index);
extern void field_sprite_group_queue(const void *source, int value,
                        float first, float second, float third);
extern s8 field_menu_count_set_bits(u32 value);

/* Places markers 0x45/0x46 beside the selected slot's entry and 0x44/0x43
   beside slot 0x4C's entry. The entry data block starts 8 bytes into the
   payload, as in the equipment_page_draw_arrows/fn_8017E4E4/fn_80177134 family. */
void moonberry_screen_place_markers(void)
{
    u8 *node;
    u8 *payload;
    u8 *resource;
    u8 *state;
    u8 *global;
    u8 *settings;
    s8 mode;

    global = (u8 *)menu_screen_table;
    settings = menu_page_records;
    mode = *(s8 *)(global + 0x0C);
    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));

    if (mode > 1) {
        node = menu_screen_table[*(u32 *)(settings + 0x7C) + 4];
        payload = *(u8 **)(node + 0x24) + 8;

        resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 0x45);
        *(float *)(resource + 0x14) = lbl_8034B150 + *(float *)(payload + 0x24);
        *(float *)(resource + 0x18) = lbl_8034B154 + *(float *)(payload + 0x28);
        field_sprite_group_queue(resource, 0, lbl_8034B158, lbl_8034B15C,
                    *(float *)(global + 0x34C));

        resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 0x46);
        *(float *)(resource + 0x14) = lbl_8034B160 + *(float *)(payload + 0x24);
        *(float *)(resource + 0x18) = lbl_8034B154 + *(float *)(payload + 0x28);
        field_sprite_group_queue(resource, 0, lbl_8034B158, lbl_8034B15C,
                    *(float *)(global + 0x34C));
    }

    if (field_menu_count_set_bits(*(u32 *)(state + 0x1C)) > 1) {
        float value;

        payload = *(u8 **)(menu_screen_table[0x4C] + 0x24) + 8;
        value = (lbl_8034B164 + *(float *)(payload + 0x24));
        resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 0x44);
        *(float *)(resource + 0x14) = value;
        *(float *)(resource + 0x18) = lbl_8034B168;
        field_sprite_group_queue(resource, 0, lbl_8034B16C, lbl_8034B15C,
                    *(float *)(global + 0x354));

        value = (lbl_8034B170 + *(float *)(payload + 0x24));
        resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 0x43);
        *(float *)(resource + 0x14) = value;
        *(float *)(resource + 0x18) = lbl_8034B168;
        field_sprite_group_queue(resource, 0, lbl_8034B16C, lbl_8034B15C,
                    *(float *)(global + 0x354));
    }
}
