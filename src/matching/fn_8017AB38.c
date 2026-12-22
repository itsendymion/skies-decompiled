typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

extern u8 menu_screen_table[];
extern u8 *field_menu_root;
extern u32 field_menu_screen;
extern void *menu_pad_index;
extern const f32 lbl_8034B038;
extern const f32 lbl_8034B03C;
extern const f32 lbl_8034B040;

extern void field_menu_release_node_boxes_and_modes(void);
extern void route_page_place_records_state0(void);
extern void route_page_place_records_state1(void);
extern void route_page_setup_records(void);
extern void route_page_refresh_options(void);
extern void panel_record_start_two_axis(void *record, f32 first, f32 second, int third, int fourth);
extern void panel_record_set_animation_state(void *record, s16 duration, u16 target);
extern int field_menu_any_node_box_busy(void);
extern int menu_input_fires(void *manager, int value);
extern void field_menu_release_node_boxes(void);
extern int route_page_step_cursor(void);
extern void route_page_slide_unselected_out(void);
extern void route_page_slide_records_out(void);
extern void field_menu_select_screen_record(int value);

static inline void fn_8017AB38_place_entries(void)
{
    int i;
    u8 *record;
    u8 *cursor;

    cursor = *(u8 **)(*(u8 **)(field_menu_root + 0x24));
    for (i = 0; i < 2; i++) {
        record = *(u8 **)(*(u8 **)(menu_screen_table + 0x22C + i * 4) + 0x24) + 8;
        panel_record_start_two_axis(record, lbl_8034B040, (f32)((i + 1) * 0x40 + 0x3D), 6, 4);
        if (*(int *)(cursor + 4) == i) {
            panel_record_set_animation_state(record, 10, i);
        } else {
            panel_record_set_animation_state(record, 15, i + 1);
        }
    }
}

int route_page_run(void)
{
    u8 *global;
    int result;

    global = menu_screen_table;

    switch (*(u32 *)(global + 0x330)) {
    case 0:
        field_menu_release_node_boxes_and_modes();
        **(u32 **)(*(u8 **)(menu_screen_table + 0x78) + 0x24) = 1;
        **(u32 **)(*(u8 **)(menu_screen_table + 0x22C) + 0x24) = 1;
        **(u32 **)(*(u8 **)(menu_screen_table + 0x230) + 0x24) = 1;
        *(f32 *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x22C) + 0x24) + 0x74) = lbl_8034B038;
        *(f32 *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x230) + 0x24) + 0x74) = lbl_8034B03C;
        route_page_place_records_state0();
        fn_8017AB38_place_entries();
        route_page_refresh_options();
        *(u32 *)(global + 0x330) = 2;
        break;
    case 1:
        field_menu_release_node_boxes_and_modes();
        **(u32 **)(*(u8 **)(menu_screen_table + 0x78) + 0x24) = 1;
        **(u32 **)(*(u8 **)(menu_screen_table + 0x22C) + 0x24) = 1;
        **(u32 **)(*(u8 **)(menu_screen_table + 0x230) + 0x24) = 1;
        *(f32 *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x22C) + 0x24) + 0x74) = lbl_8034B038;
        *(f32 *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x230) + 0x24) + 0x74) = lbl_8034B03C;
        route_page_place_records_state1();
        route_page_setup_records();
        route_page_refresh_options();
        *(u32 *)(global + 0x330) = 2;
        break;
    case 2:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(global + 0x330) = 3;
        } else if (menu_input_fires(menu_pad_index, 2) ||
                   menu_input_fires(menu_pad_index, 1)) {
            field_menu_release_node_boxes();
            *(u32 *)(global + 0x330) = 3;
        }
        break;
    case 3:
        result = route_page_step_cursor();
        switch (result) {
        case -1:
            *(u32 *)(global + 0x330) = 0x18;
            break;
        case 1:
            *(u32 *)(global + 0x330) = 0x0C;
            break;
        }
        break;
    case 12:
        route_page_slide_unselected_out();
        *(u32 *)(global + 0x330) = 0x12;
        break;
    case 18:
        if (field_menu_any_node_box_busy() == 0) {
            u8 *state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));
            int value = *(int *)(state + 4);

            switch (value) {
            case 0:
                *(u32 *)(menu_screen_table + 0x334) = 0;
                field_menu_screen = 0x10;
                field_menu_select_screen_record(0x10);
                break;
            case 1:
                *(u32 *)(menu_screen_table + 0x334) = 0;
                field_menu_screen = 0x10;
                field_menu_select_screen_record(0x10);
                break;
            default:
                *(u32 *)(menu_screen_table + 0x2FC) = 0;
                field_menu_screen = 2;
                field_menu_select_screen_record(2);
                break;
            }
        } else if (menu_input_fires(menu_pad_index, 2) ||
                   menu_input_fires(menu_pad_index, 1)) {
            u8 *state;
            int value;

            field_menu_release_node_boxes();
            state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));
            value = *(int *)(state + 4);
            switch (value) {
            case 0:
                *(u32 *)(menu_screen_table + 0x334) = 0;
                field_menu_screen = 0x10;
                field_menu_select_screen_record(0x10);
                break;
            case 1:
                *(u32 *)(menu_screen_table + 0x334) = 0;
                field_menu_screen = 0x10;
                field_menu_select_screen_record(0x10);
                break;
            default:
                *(u32 *)(menu_screen_table + 0x2FC) = 0;
                field_menu_screen = 2;
                field_menu_select_screen_record(2);
                break;
            }
        }
        break;
    case 24:
        route_page_slide_records_out();
        *(u32 *)(global + 0x330) = 0x13;
        break;
    case 19:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(menu_screen_table + 0x2FC) = 0;
            field_menu_screen = 2;
            field_menu_select_screen_record(2);
        } else if (menu_input_fires(menu_pad_index, 2) ||
                   menu_input_fires(menu_pad_index, 1)) {
            field_menu_release_node_boxes();
            *(u32 *)(menu_screen_table + 0x2FC) = 0;
            field_menu_screen = 2;
            field_menu_select_screen_record(2);
        }
        break;
    }

    return 0;
}
