typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;

typedef struct ShipEquipmentRemoveFromInventoryState {
    u8 pad_00[0x18];
    s16 first_18[5];
    s16 second_22[3];
} ShipEquipmentRemoveFromInventoryState;

extern u8 menu_screen_table[];
extern u8 *field_menu_root;
extern void *menu_pad_index;
extern u32 field_menu_screen;

extern void two_tab_list_reset_state(void);
extern void transition_screen_show_state0_records(void);
extern void two_tab_list_place_state0_records(void);
extern void two_tab_list_slide_page_in(void);
extern void two_tab_list_place_records(void);
extern void two_tab_list_slide_rows_in(void);
extern void two_tab_list_slide_rows_out(void);
extern void two_tab_list_slide_page_out(void);
extern int two_tab_list_input(void);
extern void two_tab_list_draw_arrows(void);

extern int field_menu_any_node_box_busy(void);
extern void field_menu_release_node_boxes(void);
extern void field_menu_select_screen_record(int value);
extern int menu_input_fires(void *value, int mode);
extern void *item_description_text(s16 value);
extern void field_menu_set_help_text(void *value);

int two_tab_list_run(void)
{
    ShipEquipmentRemoveFromInventoryState *table;
    u8 *global;
    int result;
    u8 *state;
    int value;

    global = menu_screen_table;
    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));
    table = (ShipEquipmentRemoveFromInventoryState *)*(u8 **)(global + 4);

    switch (*(u32 *)(global + 0x320)) {
    case 0:
        two_tab_list_reset_state();
        transition_screen_show_state0_records();
        two_tab_list_place_state0_records();
        two_tab_list_slide_page_in();
        *(u32 *)(global + 0x320) = 2;
        switch (*(int *)(state + 0x24)) {
        case 0:
            result = table->first_18[*(u32 *)(state + 4)];
            break;
        case 1:
            result = table->second_22[*(u32 *)(state + 4)];
            break;
        }
        if (result != -1) {
            field_menu_set_help_text(item_description_text((s16)result));
        } else {
            field_menu_set_help_text(0);
        }
        break;

    case 1:
        two_tab_list_reset_state();
        transition_screen_show_state0_records();
        two_tab_list_place_records();
        two_tab_list_slide_rows_in();
        *(u32 *)(global + 0x320) = 2;
        switch (*(int *)(state + 0x24)) {
        case 0:
            result = table->first_18[*(u32 *)(state + 4)];
            break;
        case 1:
            result = table->second_22[*(u32 *)(state + 4)];
            break;
        }
        if (result != -1) {
            field_menu_set_help_text(item_description_text((s16)result));
        } else {
            field_menu_set_help_text(0);
        }
        break;

    case 2:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(global + 0x320) = 3;
        } else if (menu_input_fires(menu_pad_index, 2) ||
                   menu_input_fires(menu_pad_index, 1)) {
            field_menu_release_node_boxes();
            *(u32 *)(global + 0x320) = 3;
        }
        break;

    case 3:
        value = two_tab_list_input();
        two_tab_list_draw_arrows();
        switch (value) {
        case -1:
            *(u32 *)(global + 0x320) = 0x18;
            break;
        case 1:
            *(u32 *)(global + 0x320) = 0x0C;
            break;
        }
        break;

    case 0x0C:
        two_tab_list_slide_rows_out();
        *(u32 *)(global + 0x320) = 0x12;
        break;

    case 0x12:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)((u8 *)menu_screen_table + 0x324) = 0;
            field_menu_screen = 0x0C;
            field_menu_select_screen_record(0x0C);
        } else if (menu_input_fires(menu_pad_index, 2) ||
                   menu_input_fires(menu_pad_index, 1)) {
            field_menu_release_node_boxes();
            *(u32 *)((u8 *)menu_screen_table + 0x324) = 0;
            field_menu_screen = 0x0C;
            field_menu_select_screen_record(0x0C);
        }
        break;

    case 0x18:
        two_tab_list_slide_page_out();
        *(u32 *)(global + 0x320) = 0x13;
        break;

    case 0x13:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)((u8 *)menu_screen_table + 0x2F8) = 0;
            field_menu_screen = 1;
            field_menu_select_screen_record(1);
        } else if (menu_input_fires(menu_pad_index, 2) ||
                   menu_input_fires(menu_pad_index, 1)) {
            field_menu_release_node_boxes();
            *(u32 *)((u8 *)menu_screen_table + 0x2F8) = 0;
            field_menu_screen = 1;
            field_menu_select_screen_record(1);
        }
        break;
    }

    return 0;
}
