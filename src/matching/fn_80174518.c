typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ThreeSlotPageRunPhasesOwner {
    u8 pad_00[0x24];
    u8 **slot_24;
} ThreeSlotPageRunPhasesOwner;

extern u8 *menu_screen_table[];
extern u8 menu_page_records[];
extern s8 game_progress[];
extern ThreeSlotPageRunPhasesOwner *field_menu_root;
extern u32 field_menu_screen;
extern void *menu_pad_index;
extern void *field_menu_sprites2;
extern const f32 lbl_8034AE80;
extern const f32 lbl_8034AE84;
extern const f32 lbl_8034AE88;
extern const f32 lbl_8034AE8C;
extern const f32 lbl_8034AE90;

extern void menu_record_set_five_flags(u32 *flags, s8 arg1, s8 arg2, s8 arg3, s8 arg4, s8 arg5);
extern void field_menu_set_help_text(void *value);
extern void three_slot_page_show_nodes(void);
extern void three_slot_page_place_windows(void);
extern void three_slot_page_open_windows(void);
extern void field_menu_set_status_panel_selection(s8 value);
extern void field_menu_fill_stat_row(s8 slot, s32 value, s8 state);
extern void menu_output_record_init(void *output, s8 value, s8 index, s8 active, f32 amount);
extern void *item_description_text(s16 value);
extern int field_menu_any_node_box_busy(void);
extern int menu_input_fires(void *manager, int value);
extern void field_menu_release_node_boxes(void);
extern int three_slot_page_input(void);
extern void *sprite_file_find_group(void *table, int index);
extern void field_sprite_group_queue(const void *source, int value, f32 first, f32 second, f32 third);
extern void three_slot_page_close_windows(void);
extern void field_menu_select_screen_record(int value);
extern void three_slot_page_close(void);

static inline void build_mask(u32 *out, s8 *count)
{
    s32 i;
    u32 mask;

    *out = mask = 0;
    for (i = 0; i < *count; i++) {
        mask |= 1 << i;
    }
    *out = mask;
}

int three_slot_page_run_phases(void)
{
    u8 *settings;
    u8 *global;
    u8 *state;
    u8 *record;
    s32 i;
    int selected;
    void *inner;
    s32 value;
    int mode;
    int result;
    u8 *base;
    u8 *payload;
    u8 *resource;

    state = field_menu_root->slot_24[0];
    settings = menu_page_records;
    global = (u8 *)menu_screen_table;

    switch (*(u32 *)(global + 0x314)) {
    case 0:
        *(u32 *)(state + 0x24) = *(u32 *)(settings + 0x7C);
        *(u32 *)(state + 0x28) = *(u32 *)(settings + 0x7C);
        build_mask((u32 *)(state + 0x2C), (s8 *)(global + 0x0C));
        menu_record_set_five_flags((u32 *)state, 1, 0, 0, 1, 0);
        field_menu_set_help_text(0);
        three_slot_page_show_nodes();
        three_slot_page_place_windows();
        three_slot_page_open_windows();

        selected = game_progress[*(u32 *)(settings + 0x7C) + 0x328];
        field_menu_set_status_panel_selection(selected);
        record = (u8 *)game_progress + selected * 0x5C;
        for (i = 0; i < 3; i++) {
            inner = *(void **)(*(u8 **)(menu_screen_table[0x5E + i] + 0x24) + 0xBC);
            switch (i) {
            case 0:
                value = *(s16 *)(record + 0x10);
                mode = 0;
                break;
            case 1:
                value = *(s16 *)(record + 0x12);
                mode = 1;
                break;
            case 2:
                value = *(s16 *)(record + 0x14);
                mode = 2;
                break;
            }
            field_menu_fill_stat_row(mode, value, (s8)(i + 1));
            menu_output_record_init(inner, (s8)i, mode, (s8)(i + 1), lbl_8034AE80);
        }

        switch (*(s32 *)(state + 4)) {
        case 0:
            value = *(s16 *)(record + 0x10);
            break;
        case 1:
            value = *(s16 *)(record + 0x12);
            break;
        case 2:
            value = *(s16 *)(record + 0x14);
            break;
        }
        if (value != -1) {
            field_menu_set_help_text(item_description_text((s16)value));
        } else {
            field_menu_set_help_text(0);
        }
        *(u32 *)(global + 0x314) = 2;
        break;
    case 2:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(global + 0x314) = 3;
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)(global + 0x314) = 3;
        }
        break;
    case 3:
        result = three_slot_page_input();
        base = (u8 *)menu_screen_table;
        if (*(s8 *)(base + 0x0C) > 1) {
            payload = *(u8 **)(menu_screen_table[*(u32 *)(settings + 0x7C) + 4] + 0x24) + 8;

            resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 0x45);
            *(f32 *)(resource + 0x14) = lbl_8034AE84 + *(f32 *)(payload + 0x24);
            *(f32 *)(resource + 0x18) = lbl_8034AE88 + *(f32 *)(payload + 0x28);
            field_sprite_group_queue(resource, 0, lbl_8034AE8C, lbl_8034AE80, *(f32 *)(base + 0x34C));

            resource = (u8 *)sprite_file_find_group(field_menu_sprites2, 0x46);
            *(f32 *)(resource + 0x14) = lbl_8034AE90 + *(f32 *)(payload + 0x24);
            *(f32 *)(resource + 0x18) = lbl_8034AE88 + *(f32 *)(payload + 0x28);
            field_sprite_group_queue(resource, 0, lbl_8034AE8C, lbl_8034AE80, *(f32 *)(base + 0x34C));
        }
        switch (result) {
        case -1:
            *(u32 *)(global + 0x314) = 24;
            break;
        case 1:
            *(u32 *)(global + 0x314) = 12;
            break;
        }
        break;
    case 12:
        three_slot_page_close_windows();
        *(u32 *)(global + 0x314) = 18;
        break;
    case 18:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)((u8 *)menu_screen_table + 0x318) = 0;
            field_menu_screen = 9;
            field_menu_select_screen_record(9);
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)((u8 *)menu_screen_table + 0x318) = 0;
            field_menu_screen = 9;
            field_menu_select_screen_record(9);
        }
        break;
    case 24:
        three_slot_page_close();
        *(u32 *)(global + 0x314) = 19;
        break;
    case 19:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)((u8 *)menu_screen_table + 0x300) = 0;
            field_menu_screen = 3;
            field_menu_select_screen_record(3);
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)((u8 *)menu_screen_table + 0x300) = 0;
            field_menu_screen = 3;
            field_menu_select_screen_record(3);
        }
        break;
    }

    return 0;
}
