typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef enum MoonberryScreenRunResult {
    FN8017F644_RESULT_DONE = -1,
    FN8017F644_RESULT_INVALID = 0x7FFFFFFF
} MoonberryScreenRunResult;

extern u8 menu_screen_table[];
extern u8 menu_page_records[];
extern s8 game_progress[];
extern u8 *field_menu_root;
extern u32 field_menu_screen;
extern void *menu_pad_index;

extern void party_member_learn_super_moves(int value);
extern void moonberry_screen_fill_list(void);
extern void menu_record_set_five_flags(u8 *state, int first, int second, int third,
                       int fourth, int fifth);
extern void field_menu_set_help_text(int value);
extern void moonberry_screen_show_nodes(void);
extern void moonberry_screen_place_records(void);
extern void moonberry_screen_slide_records_in(void);
extern int field_menu_any_node_box_busy(void);
extern int menu_input_fires(void *manager, int value);
extern void field_menu_release_node_boxes(void);
extern MoonberryScreenRunResult moonberry_screen_input(void);
extern void moonberry_screen_place_markers(void);
extern void moonberry_screen_slide_records_out(void);
extern void field_menu_select_screen_record(int value);

int moonberry_screen_run(void)
{
    u8 *global;
    MoonberryScreenRunResult result;

    party_member_learn_super_moves(game_progress[*(u32 *)(menu_page_records + 0x7C) + 0x328]);
    global = menu_screen_table;

    switch (*(u32 *)(global + 0x31C)) {
    case 0: {
        u8 *state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));

        moonberry_screen_fill_list();
        *(u32 *)(state + 0x6C) = 2;
        menu_record_set_five_flags(state, 1, 1, 0, 0, 0);
        *(u32 *)(state + 0x14) = 0;
        *(u32 *)(state + 0x18) = 1;
        *(u32 *)(state + 0x70) = 0;
        field_menu_set_help_text(0);
        moonberry_screen_show_nodes();
        moonberry_screen_place_records();
        moonberry_screen_slide_records_in();
        *(u32 *)(global + 0x31C) = 2;
        break;
    }
    case 2:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(global + 0x31C) = 3;
        } else if (menu_input_fires(menu_pad_index, 2) ||
                   menu_input_fires(menu_pad_index, 1)) {
            field_menu_release_node_boxes();
            *(u32 *)(global + 0x31C) = 3;
        }
        break;
    case 3:
        result = moonberry_screen_input();
        moonberry_screen_place_markers();
        switch (result) {
        case FN8017F644_RESULT_DONE:
            *(u32 *)(global + 0x31C) = 0x18;
            break;
        case FN8017F644_RESULT_INVALID:
        default:
            break;
        }
        break;
    case 24:
        *(u32 *)(*(u8 **)(*(u8 **)(global + 0x1A0) + 0x24)) = 0;
        moonberry_screen_slide_records_out();
        *(u32 *)(global + 0x31C) = 0x13;
        break;
    case 19:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(menu_screen_table + 0x300) = 0;
            field_menu_screen = 3;
            field_menu_select_screen_record(3);
        } else if (menu_input_fires(menu_pad_index, 2) ||
                   menu_input_fires(menu_pad_index, 1)) {
            field_menu_release_node_boxes();
            *(u32 *)(menu_screen_table + 0x300) = 0;
            field_menu_screen = 3;
            field_menu_select_screen_record(3);
        }
        break;
    }

    return 0;
}
