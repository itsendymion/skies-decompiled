typedef unsigned char u8;
typedef unsigned int u32;

extern u32 menu_screen_table[];
extern u8 *field_menu_root;
extern u32 field_menu_screen;
extern void *menu_pad_index;

extern void transition_screen_init_state(void);
extern void transition_screen_show_records(void);
extern void transition_screen_place_records(void);
extern void transition_screen_slide_in(void);
extern int transition_screen_input(void);
extern void transition_screen_place_page_markers(void);
extern void transition_screen_slide_out_confirm(void);
extern void transition_screen_slide_out_cancel(void);
extern int field_menu_any_node_box_busy(void);
extern int menu_input_fires(void *manager, int value);
extern void field_menu_release_node_boxes(void);
extern void field_menu_select_screen_record(int index);

int transition_screen_run(void)
{
    u8 *state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));

    switch (menu_screen_table[0xC1]) {
    case 0:
        transition_screen_init_state();
        transition_screen_show_records();
        transition_screen_place_records();
        transition_screen_slide_in();
        menu_screen_table[0xC1] = 2;
        break;
    case 2:
        if (field_menu_any_node_box_busy() == 0) {
            menu_screen_table[0xC1] = 3;
        } else if (menu_input_fires(menu_pad_index, 2) ||
                   menu_input_fires(menu_pad_index, 1)) {
            field_menu_release_node_boxes();
            menu_screen_table[0xC1] = 3;
        }
        break;
    case 3:
    {
        int result = transition_screen_input();

        transition_screen_place_page_markers();
        switch (result) {
        case -1:
            menu_screen_table[0xC1] = 24;
            break;
        case 1:
            menu_screen_table[0xC1] = 12;
            break;
        }
        break;
    }
    case 12:
        transition_screen_slide_out_confirm();
        menu_screen_table[0xC1] = 18;
        break;
    case 18:
    {
        int next;

        switch (*(int *)(state + 0x04)) {
        case 0:
            next = 0x0B;
            break;
        case 1:
            next = 0x0B;
            break;
        case 2:
            next = 0x0B;
            break;
        default:
            next = 0x0B;
            break;
        }
        if (field_menu_any_node_box_busy() == 0) {
            field_menu_screen = next;
            menu_screen_table[next + 0xBD] = 0;
            field_menu_select_screen_record(next);
        } else if (menu_input_fires(menu_pad_index, 2) ||
                   menu_input_fires(menu_pad_index, 1)) {
            field_menu_release_node_boxes();
            field_menu_screen = next;
            menu_screen_table[next + 0xBD] = 0;
            field_menu_select_screen_record(next);
        }
        break;
    }
    case 24:
        transition_screen_slide_out_cancel();
        menu_screen_table[0xC1] = 19;
        break;
    case 19:
        if (field_menu_any_node_box_busy() == 0) {
            menu_screen_table[0xBE] = 0;
            field_menu_screen = 1;
            field_menu_select_screen_record(1);
        } else if (menu_input_fires(menu_pad_index, 2) ||
                   menu_input_fires(menu_pad_index, 1)) {
            field_menu_release_node_boxes();
            menu_screen_table[0xBE] = 0;
            field_menu_screen = 1;
            field_menu_select_screen_record(1);
        }
        break;
    }

    return 0;
}
