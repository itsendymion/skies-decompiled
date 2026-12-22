typedef unsigned char u8;
typedef unsigned int u32;

extern u8 menu_screen_table[];
extern u32 field_menu_screen;
extern void *menu_pad_index;

extern const float lbl_8034AE30;
extern const float lbl_8034AE34;
extern const float lbl_8034AE38;
extern const float lbl_8034AE3C;
extern const float lbl_8034AE40;
extern const float lbl_8034AE44;

extern void field_menu_release_node_boxes_and_modes(void);
extern int field_menu_any_node_box_busy(void);
extern int menu_input_fires(void *table, int value);
extern void field_menu_release_node_boxes(void);
extern int confirm_screen_step_selection(void);
extern void confirm_screen_setup_skill_table(void);
extern void panel_record_set_target(void *record, float first, float second);
extern void panel_record_set_position(void *record, float first, float second);
extern void panel_record_start_two_axis(void *record, int duration, int mode,
                        float first, float second);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);
extern void field_menu_select_screen_record(int value);

int confirm_screen_step(void)
{
    u8 *global = menu_screen_table;

    switch (*(u32 *)(global + 0x328)) {
    case 0:
    {
        u8 *record;
        u8 *target;
        u8 *node;

        field_menu_release_node_boxes_and_modes();
        node = menu_screen_table;
        *(u32 *)(*(u8 **)(*(u8 **)(node + 0x7C) + 0x24)) = 1;
        *(float *)(*(u8 **)(*(u8 **)(node + 0x7C) + 0x24) + 0x74) =
            lbl_8034AE30;
        record = *(u8 **)(*(u8 **)(node + 0x218) + 0x24);
        *(u32 *)record = 1;
        record = *(u8 **)(*(u8 **)(node + 0x1A8) + 0x24);
        *(u32 *)record = 0;
        record = *(u8 **)(*(u8 **)(node + 0x218) + 0x24) + 8;
        panel_record_set_target(record, lbl_8034AE34, lbl_8034AE38);
        panel_record_set_position(record, lbl_8034AE34, lbl_8034AE38);
        record = *(u8 **)(*(u8 **)(node + 0x1A8) + 0x24) + 8;
        panel_record_set_target(record, lbl_8034AE3C, lbl_8034AE38);
        panel_record_set_position(record, lbl_8034AE3C, lbl_8034AE38);
        target = *(u8 **)(*(u8 **)(node + 0x218) + 0x24) + 8;
        panel_record_start_two_axis(target, 6, 4, lbl_8034AE3C, lbl_8034AE38);
        panel_record_set_animation_state(target, 0xF, 0);
        confirm_screen_setup_skill_table();
        *(u32 *)(global + 0x328) = 2;
        break;
    }
    case 2:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(global + 0x328) = 3;
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)(global + 0x328) = 3;
        }
        break;
    case 3:
    {
        int result = confirm_screen_step_selection();

        switch (result) {
        case -1:
            *(u32 *)(global + 0x328) = 0x18;
            *(u32 *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x1A8) + 0x24)) = 0;
            break;
        case 1:
            *(u32 *)(global + 0x328) = 0x0C;
            *(u32 *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x1A8) + 0x24)) = 0;
            break;
        }
        break;
    }
    case 12:
    {
        u8 *record = *(u8 **)(*(u8 **)(global + 0x218) + 0x24) + 8;

        panel_record_start_two_axis(record, 6, 4, lbl_8034AE34, lbl_8034AE38);
        panel_record_set_animation_state(record, 0xF, 0);
        *(u32 *)(global + 0x328) = 0x12;
        break;
    }
    case 18:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(menu_screen_table + 0x32C) = 0;
            field_menu_screen = 0x0E;
            field_menu_select_screen_record(0x0E);
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)(menu_screen_table + 0x32C) = 0;
            field_menu_screen = 0x0E;
            field_menu_select_screen_record(0x0E);
        }
        break;
    case 24:
    {
        u8 *record = *(u8 **)(*(u8 **)(global + 0x7C) + 0x24) + 8;

        panel_record_start_two_axis(record, 6, 4, lbl_8034AE40, lbl_8034AE44);
        panel_record_set_animation_state(record, 0xF, 1);
        record = *(u8 **)(*(u8 **)(menu_screen_table + 0x218) + 0x24) + 8;
        panel_record_start_two_axis(record, 6, 4, lbl_8034AE34, lbl_8034AE38);
        panel_record_set_animation_state(record, 0xF, 0);
        *(u32 *)(global + 0x328) = 0x13;
        break;
    }
    case 19:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(menu_screen_table + 0x2FC) = 0;
            field_menu_screen = 2;
            field_menu_select_screen_record(2);
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)(menu_screen_table + 0x2FC) = 0;
            field_menu_screen = 2;
            field_menu_select_screen_record(2);
        }
        break;
    }

    return 0;
}
