typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ResourceOffsetTable {
    u8 *base;
    u32 count;
    u32 *offsets;
} ResourceOffsetTable;

extern u8 menu_screen_table[];
extern ResourceOffsetTable *field_menu_sprites2;

extern const f32 lbl_8034B058;
extern const f32 lbl_8034B05C;
extern const f32 lbl_8034B060;
extern const f32 lbl_8034B064;
extern const f32 lbl_8034B068;
extern const f32 lbl_8034B06C;

extern int equipment_page_count_pages(void);
extern void *sprite_file_find_group(ResourceOffsetTable *table, u32 index);
extern void sprite_group_draw_quads_state2_default(void *list, u32 state_flags, u32 mode, u32 flags,
                        f32 depth, f32 auxiliary, f32 rgb, f32 alpha);

/* Draws resources 0x62/0x63 next to the selected entry's position when the
   query reports more than one item; the entry data block starts 8 bytes into
   the payload, matching the party_status_place_state_markers/fn_8017CC70 family. */
void equipment_page_draw_arrows(void)
{
    u8 *data;
    u8 *global;
    u8 *resource;

    global = menu_screen_table;
    data = *(u8 **)(*(u8 **)(global + 0x14C) + 0x24) + 8;

    if (equipment_page_count_pages() > 1) {
        resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 0x62);
        *(f32 *)(resource + 0x14) = lbl_8034B058 + *(f32 *)(data + 0x24);
        *(f32 *)(resource + 0x18) = lbl_8034B05C + *(f32 *)(data + 0x28);
        sprite_group_draw_quads_state2_default(resource, 0, 0, 1, lbl_8034B060, lbl_8034B064, lbl_8034B068,
                    *(f32 *)(global + 0x358));

        resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 0x63);
        *(f32 *)(resource + 0x14) = lbl_8034B06C + *(f32 *)(data + 0x24);
        *(f32 *)(resource + 0x18) = lbl_8034B05C + *(f32 *)(data + 0x28);
        sprite_group_draw_quads_state2_default(resource, 0, 0, 1, lbl_8034B060, lbl_8034B064, lbl_8034B068,
                    *(f32 *)(global + 0x358));
    }
}
