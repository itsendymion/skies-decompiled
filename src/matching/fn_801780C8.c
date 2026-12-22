typedef unsigned char u8;
typedef unsigned int u32;

extern u8 *menu_screen_table[];
extern u8 menu_page_records[];
extern u8 *field_menu_root;
extern u32 field_menu_screen;
extern void *menu_pad_index;

extern const float lbl_8034AF78;
extern const float lbl_8034AF7C;
extern const float lbl_8034AF80;
extern const float lbl_8034AF84;

extern void command_column_reset_for_member(void *holder);
extern void menu_record_set_five_flags(void *record, int first, int second, int third,
                        int fourth, int fifth);
extern void field_menu_set_help_text(void *value);
extern void command_column_mark_nodes_ready(void);
extern void command_column_set_option_records(void);
extern void command_column_setup_opening_records(void);
extern void command_column_reset_menu_records(void);
extern int field_menu_any_node_box_busy(void);
extern void field_menu_release_node_boxes(void);
extern int menu_input_fires(void *manager, int value);
extern int command_column_run_selection(void);
extern int command_column_queue_markers(void);
extern void panel_record_start_two_axis(void *record, int duration, int mode,
                        float first, float second);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);
extern void field_menu_select_screen_record(int value);
extern void command_column_setup_closing_records(void);

int command_column_run_phases(void)
{
    u8 *global = (u8 *)menu_screen_table;
    u32 phase = *(u32 *)(global + 0x308);

    switch (phase) {
    case 0:
    {
        u8 *holder = *(u8 **)(field_menu_root + 0x24);
        u8 *state = *(u8 **)holder;

        command_column_reset_for_member(holder);
        *(u32 *)(state + 0x6C) = 2;
        menu_record_set_five_flags(state, 1, 1, 0, 0, 0);
        field_menu_set_help_text((void *)0);
        command_column_mark_nodes_ready();
        command_column_set_option_records();
        command_column_setup_opening_records();
        *(u32 *)(global + 0x308) = 2;
        break;
    }
    case 1:
    {
        u8 *holder = *(u8 **)(field_menu_root + 0x24);
        u8 *state = *(u8 **)holder;
        u8 *record;

        command_column_reset_for_member(holder);
        *(u32 *)(state + 0x6C) = 2;
        menu_record_set_five_flags(state, 1, 1, 0, 0, 0);
        field_menu_set_help_text((void *)0);
        command_column_mark_nodes_ready();
        *(u32 *)(*(u8 **)(menu_screen_table[0x66] + 0x24)) = 1;
        command_column_reset_menu_records();

        record = *(u8 **)(menu_screen_table[
            *(u32 *)(menu_page_records + 0x7C) + 4] + 0x24) + 8;
        panel_record_start_two_axis(record, 6, 4, lbl_8034AF78, lbl_8034AF7C);
        panel_record_set_animation_state(record, 0xF, 0);

        record = *(u8 **)(menu_screen_table[
            *(u32 *)(menu_page_records + 0x16C) + 0x23] + 0x24) + 8;
        panel_record_start_two_axis(record, 6, 4, lbl_8034AF78, lbl_8034AF80);
        panel_record_set_animation_state(record, 0xF, 1);

        *(u32 *)(global + 0x308) = 2;
        break;
    }
    case 2:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(global + 0x308) = 3;
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)(global + 0x308) = 3;
        }
        break;
    case 3:
    {
        int result = command_column_run_selection();

        command_column_queue_markers();
        switch (result) {
        case -1:
            *(u32 *)(global + 0x308) = 24;
            break;
        case 1:
            *(u32 *)(global + 0x308) = 12;
            break;
        }
        break;
    }
    case 12:
    {
        u8 *record = *(u8 **)(menu_screen_table[
            *(u32 *)(menu_page_records + 0x7C) + 4] + 0x24) + 8;

        panel_record_start_two_axis(record, 6, 5, lbl_8034AF84, lbl_8034AF7C);
        panel_record_set_animation_state(record, 0xF, 0);

        record = *(u8 **)(menu_screen_table[
            *(u32 *)(menu_page_records + 0x16C) + 0x23] + 0x24) + 8;
        panel_record_start_two_axis(record, 6, 5, lbl_8034AF84, lbl_8034AF80);
        panel_record_set_animation_state(record, 0xF, 1);
        *(u32 *)(global + 0x308) = 18;
        break;
    }
    case 18:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)((u8 *)menu_screen_table + 0x30C) = 0;
            field_menu_screen = 6;
            field_menu_select_screen_record(6);
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)((u8 *)menu_screen_table + 0x30C) = 0;
            field_menu_screen = 6;
            field_menu_select_screen_record(6);
        }
        break;
    case 24:
    {
        u8 *node = *(u8 **)(global + 0x198);
        u8 *payload = *(u8 **)(node + 0x24);

        *(u32 *)payload = 0;
        command_column_setup_closing_records();
        *(u32 *)(global + 0x308) = 19;
        break;
    }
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
