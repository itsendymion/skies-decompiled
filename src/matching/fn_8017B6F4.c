typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

extern u8 menu_screen_table[];
extern u8 menu_page_records[];
extern u8 *field_menu_root;
extern u32 field_menu_screen;
extern void *menu_pad_index;

extern void inventory_query_run(void *entry, s8 selector, int value, int flags,
                        int mode);
extern int inventory_query_row_count(s8 selector, s8 value, int mode, s8 flags);
extern void equipment_page_reset_selection(void);
extern void equipment_page_setup_compare(void);
extern void equipment_page_place_records(void);
extern void equipment_page_slide_back(void);
extern void command_list_entry_init(void *descriptor, s8 byte_02, s8 byte_01,
                        s8 byte_00, s8 variant);
extern int equipment_page_selected_id(void);
extern void *item_description_text(s16 value);
extern void field_menu_set_help_text(void *value);
extern int field_menu_any_node_box_busy(void);
extern int menu_input_fires(void *manager, int value);
extern void field_menu_release_node_boxes(void);
extern int equipment_page_compare_input(void);
extern int equipment_page_draw_arrows(void);
extern void equipment_page_slide_in(void);
extern void field_menu_select_screen_record(int value);

int equipment_page_run(void)
{
    u8 query[0x88];
    u8 *state;
    int i;
    int count;
    int result;
    s32 index;
    u8 *global;
    u8 *config;

    config = menu_page_records;
    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));
    index = *(s32 *)(config + 0x52C);

    inventory_query_run(query, (s8)index, *(s32 *)(config + 0x54C) + 6,
                *(s32 *)(state + 0x44), 4);

    *(u32 *)(state + 0x4C) = 0;
    for (i = 0; i < (s8)query[9]; i++) {
        *(u32 *)(state + 0x4C) |= 1 << i;
    }

    *(u32 *)(state + 0x0C) = 0;
    count = inventory_query_row_count((s8)index,
                        (s8)(*(s32 *)(config + 0x54C) + 6), 4,
                        (s8)*(s32 *)(state + 0x44));
    for (i = 0; i < count; i++) {
        *(u32 *)(state + 0x0C) |= 1 << i;
    }

    global = menu_screen_table;
    switch (*(u32 *)(global + 0x324)) {
    case 0:
        equipment_page_reset_selection();
        equipment_page_setup_compare();
        equipment_page_place_records();
        equipment_page_slide_back();
        command_list_entry_init(
            *(void **)(*(u8 **)(*(u8 **)(menu_screen_table + 0x160) + 0x24) + 0xBC),
            (s8)*(s32 *)(config + 0x52C),
            (s8)(*(s32 *)(config + 0x54C) + 6), 4,
            (s8)*(s32 *)(state + 0x44));
        result = equipment_page_selected_id();
        if (result != -1) {
            field_menu_set_help_text(item_description_text((s16)result));
        } else {
            field_menu_set_help_text((void *)0);
        }
        *(u32 *)(global + 0x324) = 2;
        break;
    case 2:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(global + 0x324) = 3;
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)(global + 0x324) = 3;
        }
        break;
    case 3:
    {
        int phase = equipment_page_compare_input();

        equipment_page_draw_arrows();
        switch (phase) {
        case -1:
            *(u32 *)(global + 0x324) = 0x18;
            *(u32 *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x1A4) + 0x24)) = 0;
            break;
        case 1:
            *(u32 *)(global + 0x324) = 0x0C;
            break;
        }
        break;
    }
    case 12:
        *(u32 *)(global + 0x324) = 0x12;
        break;
    case 18:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(global + 0x324) = 0;
            field_menu_screen = 0x0C;
            field_menu_select_screen_record(0x0C);
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)(global + 0x324) = 0;
            field_menu_screen = 0x0C;
            field_menu_select_screen_record(0x0C);
        }
        break;
    case 24:
        equipment_page_slide_in();
        *(u32 *)(global + 0x324) = 0x13;
        break;
    case 19:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(menu_screen_table + 0x320) = 1;
            field_menu_screen = 0x0B;
            field_menu_select_screen_record(0x0B);
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)(menu_screen_table + 0x320) = 1;
            field_menu_screen = 0x0B;
            field_menu_select_screen_record(0x0B);
        }
        break;
    }

    return 0;
}
