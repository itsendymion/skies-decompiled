typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct SelectionScreenRunPhasesOwner {
    u8 pad_00[0x24];
    u8 **records_24;
} SelectionScreenRunPhasesOwner;

typedef struct SelectionScreenRunPhasesConfig {
    u8 pad_000[0x7C];
    int selector_07C;
    u8 pad_080[0xEC];
    int selector_16C;
    u8 pad_170[0x254];
    int index_3C4;
} SelectionScreenRunPhasesConfig;

typedef struct SelectionScreenRunPhasesSelectorTable {
    u8 pad_000[0x328];
    s8 selectors_328[1];
} SelectionScreenRunPhasesSelectorTable;

typedef struct SelectionScreenRunPhasesPayload {
    u8 pad_00[0xBC];
    void *field_BC;
} SelectionScreenRunPhasesPayload;

typedef struct SelectionScreenRunPhasesNode {
    u8 pad_00[0x24];
    SelectionScreenRunPhasesPayload *payload_24;
} SelectionScreenRunPhasesNode;

typedef struct SelectionScreenRunPhasesQueryRow {
    u8 field_00;
    u8 field_01;
    u8 field_02;
    u8 field_03;
    u8 field_04;
    u8 field_05;
    unsigned short field_06;
    u8 field_08;
    u8 field_09;
    u8 field_0A;
    u8 field_0B;
    u32 field_0C;
    void *value_10;
} SelectionScreenRunPhasesQueryRow;

typedef struct SelectionScreenRunPhasesQuery {
    int field_00;
    int field_04;
    u8 field_08;
    u8 field_09;
    u8 field_0A;
    u8 field_0B;
    u32 field_0C;
    SelectionScreenRunPhasesQueryRow rows[6];
} SelectionScreenRunPhasesQuery;

extern SelectionScreenRunPhasesNode *menu_screen_table[];
extern SelectionScreenRunPhasesConfig menu_page_records;
extern SelectionScreenRunPhasesSelectorTable game_progress;
extern SelectionScreenRunPhasesOwner *field_menu_root;
extern void *menu_pad_index;
extern int field_menu_screen;

extern const float lbl_8034AEC8;
extern const float lbl_8034AED4;
extern const float lbl_8034AED8;

extern void selection_screen_setup_six_entry_display(void);
extern void selection_screen_mark_nodes_ready(void);
extern void command_list_entry_init(void *, s8, s8, s8, s8);
extern void command_row_bind_selection_record(void *, void *);
extern void inventory_query_run(SelectionScreenRunPhasesQuery *, s8, int, int, int);
extern void field_menu_set_help_text(void *);
extern void field_menu_apply_query_row_to_stats(void);
extern int inventory_query_row_count(s8, s8, int, int);
extern void selection_screen_setup_payload_records(void);
extern void selection_screen_setup_animation_records(void);
extern void selection_screen_open_empty_page(void);
extern int field_menu_any_node_box_busy(void);
extern int menu_input_fires(void *, int);
extern void field_menu_release_node_boxes(void);
extern int selection_screen_navigate(void);
extern int selection_screen_place_effect_pair(void);
extern void panel_record_start_two_axis(void *, int, int, float, float);
extern void panel_record_set_animation_state(void *, int, int);
extern void field_menu_select_screen_record(int);
extern void selection_screen_close_page(void);

static inline u8 *Fn801759F0Entry(u32 index, u32 offset)
{
    return (u8 *)menu_screen_table[index + offset];
}

int selection_screen_run_phases(void)
{
    u8 *record = field_menu_root->records_24[0];
    SelectionScreenRunPhasesConfig *settings = &menu_page_records;
    u8 *global = (u8 *)menu_screen_table;
    int result;

    switch (*(u32 *)(global + 0x318)) {
    case 0:
    case 1:
    {
        SelectionScreenRunPhasesQuery query;
        int value;
        const s8 *table;
        int index;
        void *descriptor;

        selection_screen_setup_six_entry_display();
        selection_screen_mark_nodes_ready();
        index = settings->index_3C4;
        descriptor = menu_screen_table[index + 0x47]->payload_24->field_BC;
        table = game_progress.selectors_328;
        value = table[settings->selector_07C];

        command_list_entry_init(descriptor, (s8)value, (s8)(index + 1), 3, 0);
        command_row_bind_selection_record(
            *(u8 **)(*(u8 **)(*(u8 **)((u8 *)menu_screen_table + 0x18C) + 0x24) +
                      0xBC),
            record);
        value = table[settings->selector_07C];
        inventory_query_run(
            &query,
            (s8)value,
            settings->index_3C4 + 1, *(u32 *)(record + 0x44),
            3);
        field_menu_set_help_text(query.rows[*(u32 *)(record + 4)].value_10);
        field_menu_apply_query_row_to_stats();
        if (inventory_query_row_count((s8)value,
                        (s8)(settings->index_3C4 + 1), 3, 0) > 0) {
            selection_screen_setup_payload_records();
            selection_screen_setup_animation_records();
            *(u32 *)(global + 0x318) = 2;
        } else {
            selection_screen_setup_payload_records();
            selection_screen_open_empty_page();
            *(u32 *)(global + 0x318) = 2;
        }
        break;
    }
    case 2:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(global + 0x318) = 3;
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)(global + 0x318) = 3;
        }
        break;
    case 3:
    {
        result = selection_screen_navigate();

        selection_screen_place_effect_pair();
        switch (result) {
        case -1:
            *(u32 *)(*(u8 **)(*(u8 **)((u8 *)menu_screen_table + 0x19C) + 0x24)) = 0;
            *(u32 *)(global + 0x318) = 24;
            break;
        case 1:
            *(u32 *)(global + 0x318) = 12;
            break;
        }
        break;
    }
    case 12:
    {
        u32 index;
        void *record3;

        index = menu_page_records.selector_07C;
        record = Fn801759F0Entry(index, 4);
        record = *(u8 **)(record + 0x24) + 8;
        panel_record_start_two_axis(record, 6, 4, lbl_8034AEC8, lbl_8034AED4);
        panel_record_set_animation_state(record, 15, 0);
        index = menu_page_records.selector_16C;
        record3 = Fn801759F0Entry(index, 0x23);
        record3 = (void *)(*(u8 **)((u8 *)record3 + 0x24) + 8);
        panel_record_start_two_axis(record3, 6, 4, lbl_8034AEC8, lbl_8034AED8);
        panel_record_set_animation_state(record3, 15, 1);
        *(u32 *)(global + 0x318) = 18;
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
        selection_screen_close_page();
        *(u32 *)(global + 0x318) = 19;
        break;
    case 19:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)((u8 *)menu_screen_table + 0x314) = 0;
            field_menu_screen = 8;
            field_menu_select_screen_record(8);
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)((u8 *)menu_screen_table + 0x314) = 0;
            field_menu_screen = 8;
            field_menu_select_screen_record(8);
        }
        break;
    }

    return 0;
}
