typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Node {
    u8 pad[0x24];
    u8 *payload;
} Node;
typedef struct Owner {
    u8 pad[0x24];
    u8 **records;
} Owner;
extern Node *menu_screen_table[];
extern Owner *field_menu_root;
extern void *menu_pad_index;
extern int field_menu_screen;
extern const float lbl_8034AFD0, lbl_8034AFD4, lbl_8034AFD8, lbl_8034AFDC, lbl_8034AFE0,
    lbl_8034AFE4;
extern void field_menu_release_node_boxes_and_modes(void);
extern int field_menu_list_node_87_or_88(void), field_menu_list_node_8e_or_90(void), field_menu_list_mode_const_10(void), field_menu_list_mode_is_1(void);
extern void panel_record_set_target(void *, float, float), panel_record_set_position(void *, float, float),
    panel_record_reset_to_lower(void *);
extern void panel_record_start_two_axis(void *, int, int, float, float), panel_record_set_animation_state(void *, int, int);
extern void menu_record_set_five_flags(void *, int, int, int, int, int);
extern int field_menu_any_node_box_busy(void), menu_input_fires(void *, int), item_placement_run_selection(void);
extern void field_menu_release_node_boxes(void), field_menu_select_screen_record(int), named_route_unload(int);
static inline void finish(void) {
    *(int *)((u8 *)menu_screen_table + 0x2F4 + field_menu_list_mode_const_10() * 4) = 1;
    field_menu_screen = field_menu_list_mode_const_10();
    field_menu_select_screen_record(field_menu_list_mode_const_10());
    named_route_unload(field_menu_list_mode_is_1());
}
static inline void close_panel(void) {
    u8 *p = menu_screen_table[field_menu_list_node_8e_or_90() + 4]->payload + 8;
    panel_record_start_two_axis(p, 6, 5, lbl_8034AFDC, lbl_8034AFE0);
    panel_record_set_animation_state(p, 15, 0);
}
int confirmation_panel_run_phases(void) {
    u8 *global = (u8 *)menu_screen_table;
    u8 *p;
    switch (*(u32 *)(global + 0x338)) {
    case 0:
        field_menu_release_node_boxes_and_modes();
        *(int *)menu_screen_table[field_menu_list_node_87_or_88() + 4]->payload = 1;
        *(float *)(menu_screen_table[field_menu_list_node_87_or_88() + 4]->payload + 0x74) = lbl_8034AFD0;
        *(int *)menu_screen_table[field_menu_list_node_8e_or_90() + 4]->payload = 1;
        p = menu_screen_table[field_menu_list_node_87_or_88() + 4]->payload + 8;
        panel_record_set_target(p, lbl_8034AFD4, lbl_8034AFD8);
        panel_record_set_position(p, lbl_8034AFD4, lbl_8034AFD8);
        p = menu_screen_table[field_menu_list_node_8e_or_90() + 4]->payload + 8;
        panel_record_reset_to_lower(p);
        panel_record_set_target(p, lbl_8034AFDC, lbl_8034AFE0);
        panel_record_set_position(p, lbl_8034AFDC, lbl_8034AFE0);
        p = menu_screen_table[field_menu_list_node_8e_or_90() + 4]->payload + 8;
        panel_record_start_two_axis(p, 6, 4, lbl_8034AFE4, lbl_8034AFE0);
        panel_record_set_animation_state(p, 15, 0);
        p = field_menu_root->records[0];
        *(int *)(p + 0xC) = 0;
        *(int *)(p + 0x4C) = 0;
        menu_record_set_five_flags(p, 1, 0, 0, 0, 1);
        *(int *)(p + 0x6C) = 6;
        *(u32 *)(global + 0x338) = 2;
        break;
    case 2:
        if (!field_menu_any_node_box_busy())
            *(u32 *)(global + 0x338) = 3;
        else if (menu_input_fires(menu_pad_index, 2) || menu_input_fires(menu_pad_index, 1)) {
            field_menu_release_node_boxes();
            *(u32 *)(global + 0x338) = 3;
        }
        break;
    case 3:
        switch (item_placement_run_selection()) {
        case -1:
            *(u32 *)(global + 0x338) = 24;
            break;
        case 0:
            break;
        case 1:
            *(u32 *)(global + 0x338) = 12;
            break;
        }
        break;
    case 12:
        close_panel();
        *(u32 *)(global + 0x338) = 18;
        break;
    case 18:
        if (!field_menu_any_node_box_busy())
            finish();
        else if (menu_input_fires(menu_pad_index, 2) || menu_input_fires(menu_pad_index, 1)) {
            field_menu_release_node_boxes();
            finish();
        }
        break;
    case 24:
        close_panel();
        *(u32 *)(global + 0x338) = 19;
        break;
    case 19:
        if (!field_menu_any_node_box_busy())
            finish();
        else if (menu_input_fires(menu_pad_index, 2) || menu_input_fires(menu_pad_index, 1)) {
            field_menu_release_node_boxes();
            finish();
        }
        break;
    }
    return 0;
}
