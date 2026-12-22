typedef unsigned char u8;
typedef unsigned int u32;

typedef struct SelectionEditorRunPhasesOwner {
    u8 pad_00[0x24];
    u8 **records_24;
} SelectionEditorRunPhasesOwner;

extern u8 *menu_screen_table[];
extern u8 menu_page_records[];
extern SelectionEditorRunPhasesOwner *field_menu_root;
extern void *menu_pad_index;
extern u32 field_menu_screen;

extern const float lbl_8034AF20;
extern const float lbl_8034AF24;
extern const float lbl_8034AF28;
extern const float lbl_8034AF2C;

extern void selection_editor_setup_option_state(void);
extern void selection_editor_mark_nodes_ready(void);
extern void selection_editor_set_option_records(void);
extern void selection_editor_animate_opening_records(void);
extern void selection_editor_reset_menu_records(void);
extern int selection_editor_run_two_mode(void);
extern void selection_editor_place_markers(void);
extern void selection_editor_setup_closing_records(void);
extern int field_menu_any_node_box_busy(void);
extern int menu_input_fires(void *manager, int slot);
extern void field_menu_release_node_boxes(void);
extern void field_menu_select_screen_record(int index);
extern void menu_record_set_five_flags(void *state, int arg1, int arg2, int arg3, int arg4,
                        int arg5);
extern void panel_record_start_two_axis(void *record, int duration, int field_48,
                        float field_0c, float field_10);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);

static inline u8 *Fn80176D70Entry(u32 index, u32 offset)
{
    return menu_screen_table[index + offset];
}

int selection_editor_run_phases(void)
{
    u8 *record = field_menu_root->records_24[0];
    u8 **global = menu_screen_table;

    switch (*(u32 *)((u8 *)global + 0x310)) {
    case 0:
        selection_editor_setup_option_state();
        selection_editor_mark_nodes_ready();
        selection_editor_set_option_records();
        selection_editor_animate_opening_records();
        *(u32 *)((u8 *)global + 0x310) = 2;
        break;

    case 1:
    {
        u8 *payload;
        u8 *ui_record;
        u32 index;

        selection_editor_mark_nodes_ready();
        *(u32 *)(*(u8 **)(*(u8 **)((u8 *)menu_screen_table + 0x194) + 0x24)) = 1;
        selection_editor_reset_menu_records();

        index = *(u32 *)(menu_page_records + 0x7C);
        ui_record = menu_screen_table[index + 4];
        payload = *(u8 **)(ui_record + 0x24);
        ui_record = payload + 8;
        panel_record_start_two_axis(ui_record, 6, 4, lbl_8034AF20, lbl_8034AF24);
        panel_record_set_animation_state(ui_record, 0xF, 0);

        index = *(u32 *)(menu_page_records + 0x16C);
        ui_record = menu_screen_table[index + 0x23];
        payload = *(u8 **)(ui_record + 0x24);
        ui_record = payload + 8;
        panel_record_start_two_axis(ui_record, 6, 4, lbl_8034AF20, lbl_8034AF28);
        panel_record_set_animation_state(ui_record, 0xF, 1);

        *(u32 *)(record + 0x6C) = 1;
        menu_record_set_five_flags(record, 1, 0, 0, 0, 1);
        *(u32 *)((u8 *)global + 0x310) = 2;
        break;
    }

    case 2:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)((u8 *)global + 0x310) = 3;
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)((u8 *)global + 0x310) = 3;
        }
        break;

    case 3:
    {
        int result = selection_editor_run_two_mode();

        selection_editor_place_markers();
        switch (result) {
        case -1:
            *(u32 *)((u8 *)global + 0x310) = 0x18;
            break;
        case 1:
            *(u32 *)((u8 *)global + 0x310) = 0x0C;
            break;
        }
        break;
    }

    case 12:
    {
        u32 index;
        void *second_record;

        index = *(u32 *)(menu_page_records + 0x7C);
        record = Fn80176D70Entry(index, 4);
        record = *(u8 **)(record + 0x24) + 8;
        panel_record_start_two_axis(record, 6, 5, lbl_8034AF2C, lbl_8034AF24);
        panel_record_set_animation_state(record, 0xF, 0);

        index = *(u32 *)(menu_page_records + 0x16C);
        second_record = Fn80176D70Entry(index, 0x23);
        second_record = (void *)(*(u8 **)((u8 *)second_record + 0x24) + 8);
        panel_record_start_two_axis(second_record, 6, 5, lbl_8034AF2C, lbl_8034AF28);
        panel_record_set_animation_state(second_record, 0xF, 1);

        *(u32 *)((u8 *)global + 0x310) = 0x12;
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
        selection_editor_setup_closing_records();
        *(u32 *)((u8 *)global + 0x310) = 0x13;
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
