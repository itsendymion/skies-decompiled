typedef unsigned char u8;
typedef unsigned int u32;

typedef int (*Fn80184F68Callback)(void);

typedef struct CallbackCursor {
    int index;
    Fn80184F68Callback *callback;
    u8 **entry;
} CallbackCursor;

extern u8 menu_screen_table[];
extern Fn80184F68Callback formation_slot_available[5];
extern int field_menu_screen;
extern int formation_mode;
extern const float lbl_8034B220;
extern void *menu_pad_index;

extern void field_menu_release_node_boxes_and_modes(void);
extern int flags_ac8_count_set(void);
extern void formation_screen_refresh_options(void);
extern void formation_screen_reset_rows(void);
extern void formation_screen_place_rows_alternate(void);
extern int field_menu_any_node_box_busy(void);
extern void field_menu_release_node_boxes(void);
extern int formation_screen_input(void);
extern void formation_screen_place_rows_selected_apart(void);
extern void formation_screen_place_rows(void);
extern int menu_input_fires(void *manager, int value);
extern void formation_screen_open_choice(void);
extern void field_menu_select_screen_record(int value);

int formation_screen_run_transitions(void)
{
    u8 *global = menu_screen_table;

    switch (*(u32 *)(global + 0x2FC)) {
    case 0:
    {
        CallbackCursor cursor;

        field_menu_release_node_boxes_and_modes();
        cursor.index = 0;
        cursor.callback = formation_slot_available;
        cursor.entry = (u8 **)menu_screen_table;
        for (; cursor.index < 4;
             cursor.index++, cursor.callback++, cursor.entry++) {
            if ((*cursor.callback)() != 0) {
                *(u32 *)(*(u8 **)(*(u8 **)((u8 *)cursor.entry + 0x78) + 0x24)) = 1;
            }
        }
        *(float *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x7C) + 0x24) + 0x74) =
            lbl_8034B220;
        *(u32 *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x88) + 0x24)) = 1;
        formation_mode = flags_ac8_count_set();
        formation_screen_refresh_options();
        formation_screen_reset_rows();
        formation_screen_place_rows_alternate();
        *(u32 *)(global + 0x2FC) = 2;
        break;
    }
    case 2:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(global + 0x2FC) = 3;
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)(global + 0x2FC) = 3;
        }
        break;
    case 3:
    {
        int result = formation_screen_input();

        switch (result) {
        case -1:
            *(u32 *)(global + 0x2FC) = 0x18;
            break;
        case 1:
            *(u32 *)(global + 0x2FC) = 0x0C;
            break;
        }
        break;
    }
    case 0x0C:
        formation_screen_place_rows_selected_apart();
        *(u32 *)(global + 0x2FC) = 0x12;
        break;
    case 0x12:
        if (field_menu_any_node_box_busy() == 0) {
            formation_screen_open_choice();
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            formation_screen_open_choice();
        }
        break;
    case 0x18:
        formation_screen_place_rows();
        *(u32 *)(global + 0x2FC) = 0x13;
        break;
    case 0x13:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(menu_screen_table + 0x2F8) = 0;
            field_menu_screen = 1;
            field_menu_select_screen_record(1);
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)(menu_screen_table + 0x2F8) = 0;
            field_menu_screen = 1;
            field_menu_select_screen_record(1);
        }
        break;
    }

    return 0;
}
