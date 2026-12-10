typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ResourceOffsetTable {
    u8 *base;
    unsigned int count;
    unsigned int *offsets;
} ResourceOffsetTable;

extern u8 menu_screen_table[];
extern u8 menu_page_records[];
extern s8 game_progress[];
extern u8 *field_menu_root;
extern ResourceOffsetTable *field_menu_sprites2;

extern const f32 lbl_8034AEDC;
extern const f32 lbl_8034AEE0;
extern const f32 lbl_8034AEE4;
extern const f32 lbl_8034AEE8;
extern const f32 lbl_8034AEEC;
extern const f32 lbl_8034AEF0;

extern int inventory_query_page_count(s8 arg0, s8 arg1, int mode, s8 arg3);
extern void *sprite_file_find_group(ResourceOffsetTable *table, u32 index);
extern void sprite_group_draw_quads_state2_default(void *resource, s32 a, s32 b, s32 c,
                        f32 first, f32 second, f32 third, f32 fourth);

/* Spawns effects 0x62/0x63 beside the 0x114 node when inventory_query_page_count reports more
   than one value. The entry data block starts 8 bytes into the node payload. */
void selection_screen_place_effect_pair(void)
{
    u8 *config;
    u8 *global;
    u8 *record;
    u8 *resource;
    u8 *state;
    s32 selector;

    config = menu_page_records;
    global = menu_screen_table;
    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));
    record = *(u8 **)(*(u8 **)(global + 0x114) + 0x24) + 8;
    selector = game_progress[0x328 + *(u32 *)(config + 0x7C)];
    if (inventory_query_page_count(selector, (s8)(*(u32 *)(config + 0x3C4) + 1), 3,
                    (s8)*(u32 *)(state + 0x44)) > 1) {
        resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 98);
        *(f32 *)(resource + 0x14) = lbl_8034AEDC + *(f32 *)(record + 0x24);
        *(f32 *)(resource + 0x18) = lbl_8034AEE0 + *(f32 *)(record + 0x28);
        sprite_group_draw_quads_state2_default(resource, 0, 0, 1, lbl_8034AEE4, lbl_8034AEE8, lbl_8034AEEC,
                    *(f32 *)(global + 0x358));

        resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 99);
        *(f32 *)(resource + 0x14) = lbl_8034AEF0 + *(f32 *)(record + 0x24);
        *(f32 *)(resource + 0x18) = lbl_8034AEE0 + *(f32 *)(record + 0x28);
        sprite_group_draw_quads_state2_default(resource, 0, 0, 1, lbl_8034AEE4, lbl_8034AEE8, lbl_8034AEEC,
                    *(f32 *)(global + 0x358));
    }
}
