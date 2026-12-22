typedef unsigned char u8;
typedef unsigned int u32;

extern u8 menu_screen_table[];
extern u8 *field_menu_root;
extern u32 field_menu_screen;
extern void *menu_pad_index;

extern void party_status_switch_nodes_on(void);
extern void party_status_reset_rows(void);
extern void party_status_place_rows_cursor(void);
extern void party_status_set_targets(void);
extern void party_status_give_member_icons(void);
extern int field_menu_any_node_box_busy(void);
extern int menu_input_fires(void *manager, int value);
extern void field_menu_release_node_boxes(void);
extern int party_status_input(void);
extern void party_status_place_state_markers(void);
extern void party_status_animate_rows(void);
extern void party_status_place_rows(void);
extern void field_menu_select_screen_record(int value);

int party_status_run_transitions(void)
{
    u8 *global;
    int result;

    global = menu_screen_table;

    switch (*(u32 *)(global + 0x2F8)) {
    case 0:
        party_status_switch_nodes_on();
        party_status_reset_rows();
        party_status_place_rows_cursor();
        party_status_set_targets();
        party_status_give_member_icons();
        *(u32 *)(global + 0x2F8) = 2;
        break;
    case 2:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(global + 0x2F8) = 3;
        } else if (menu_input_fires(menu_pad_index, 2) ||
                   menu_input_fires(menu_pad_index, 1)) {
            field_menu_release_node_boxes();
            *(u32 *)(global + 0x2F8) = 3;
        }
        break;
    case 3:
        result = party_status_input();
        party_status_place_state_markers();
        switch (result) {
        case -1:
            *(u32 *)(global + 0x2F8) = 0x18;
            break;
        case 1:
            *(u32 *)(global + 0x2F8) = 0x0C;
            break;
        }
        break;
    case 12:
        party_status_animate_rows();
        *(u32 *)(global + 0x2F8) = 0x12;
        break;
    case 18:
        if (field_menu_any_node_box_busy() == 0) {
            u8 *state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));
            int value = *(int *)(state + 4);

            switch (value) {
            case 4:
                *(u32 *)(menu_screen_table + 0x320) = 0;
                field_menu_screen = 0x0B;
                field_menu_select_screen_record(0x0B);
                break;
            case 5:
                *(u32 *)(menu_screen_table + 0x2FC) = 0;
                field_menu_screen = 2;
                field_menu_select_screen_record(2);
                break;
            default:
                *(u32 *)(menu_screen_table + 0x300) = 0;
                field_menu_screen = 3;
                field_menu_select_screen_record(3);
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
            case 4:
                *(u32 *)(menu_screen_table + 0x320) = 0;
                field_menu_screen = 0x0B;
                field_menu_select_screen_record(0x0B);
                break;
            case 5:
                *(u32 *)(menu_screen_table + 0x2FC) = 0;
                field_menu_screen = 2;
                field_menu_select_screen_record(2);
                break;
            default:
                *(u32 *)(menu_screen_table + 0x300) = 0;
                field_menu_screen = 3;
                field_menu_select_screen_record(3);
                break;
            }
        }
        break;
    case 24:
        party_status_place_rows();
        *(u32 *)(global + 0x2F8) = 0x13;
        break;
    case 19:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(menu_screen_table + 0x2F4) = 0;
            field_menu_screen = 0;
            field_menu_select_screen_record(0);
        } else if (menu_input_fires(menu_pad_index, 2) ||
                   menu_input_fires(menu_pad_index, 1)) {
            field_menu_release_node_boxes();
            *(u32 *)(menu_screen_table + 0x2F4) = 0;
            field_menu_screen = 0;
            field_menu_select_screen_record(0);
        }
        break;
    }

    return 0;
}
