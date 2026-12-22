typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ScreenNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} ScreenNode;

/* menu_screen_table: screen globals; node table at 0x10, per-screen state words at 0x2F4. */
typedef struct ScreenGlobals {
    u8 pad_00[0x10];
    ScreenNode *nodes_10[0xB9];
    u32 state_2F4[0x10];
} ScreenGlobals;

extern ScreenGlobals menu_screen_table;
extern u8 menu_page_records[];
extern s8 game_progress[];
extern u8 *field_menu_root;
extern u32 field_menu_screen;
extern void *menu_pad_index;

extern void character_screen_init_state(void);
extern void character_screen_activate_nodes(void);
extern void character_screen_place_node_boxes(void);
extern void character_screen_place_rows(void);
/* Caller-side views: the
 * kind byte is read as s8 and passed sign-extended (retail `lbzx rK; extsb rK,
 * rK`, `mr r4, r31`), while the accepted callees read a byte (field_menu_set_party_panel_selection u8,
 * character_screen_set_member_icon s8, command_list_entry_init s8). Retail also passes the config slot to
 * character_screen_set_member_icon in r4 (`extsb r4, r0` at 0x8016F728); the accepted callee never
 * reads it. Standing allowance. */
extern void field_menu_set_party_panel_selection(int kind);
extern void character_screen_set_member_icon(int kind, s8 slot);
extern int field_menu_any_node_box_busy(void);
extern int menu_input_fires(void *manager, int value);
extern void field_menu_release_node_boxes(void);
extern int character_screen_input_step(void);
extern void character_screen_place_cursors(void);
extern void character_screen_open_confirm_rows(void);
extern void command_list_entry_init(void *descriptor, int kind, s8 index, s8 mode, s8 variant);
extern void character_screen_close_confirm_rows(void);
extern void field_menu_select_screen_record(int screen);

int character_screen_controller(void)
{
    ScreenGlobals *global;
    u8 *config;
    u8 *state;
    int i;

    config = menu_page_records;
    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));
    global = &menu_screen_table;

    switch (global->state_2F4[3]) {
    case 0:
        character_screen_init_state();
        character_screen_activate_nodes();
        character_screen_place_node_boxes();
        character_screen_place_rows();
        field_menu_set_party_panel_selection(game_progress[*(int *)(config + 0x7C) + 0x328]);
        character_screen_set_member_icon(game_progress[*(int *)(config + 0x7C) + 0x328], *(int *)(config + 0x7C));
        global->state_2F4[3] = 2;
        break;
    case 2:
        if (field_menu_any_node_box_busy() == 0) {
            global->state_2F4[3] = 3;
        } else if (menu_input_fires(menu_pad_index, 2) ||
                   menu_input_fires(menu_pad_index, 1)) {
            field_menu_release_node_boxes();
            global->state_2F4[3] = 3;
        }
        break;
    case 3: {
        int result;

        result = character_screen_input_step();
        character_screen_place_cursors();
        switch (result) {
        case -1:
            global->state_2F4[3] = 24;
            break;
        case 1:
            global->state_2F4[3] = 12;
            break;
        }
        break;
    }
    case 12:
        character_screen_open_confirm_rows();
        global->state_2F4[3] = 18;
        break;
    case 18: {
        /* Unsupported selector values leave these unset, as in retail. */
        int next;
        int mode;
        int variant;
        int kind;

        if (field_menu_any_node_box_busy() == 0) {
            switch (*(int *)(state + 0x04)) {
            case 0:
                next = 7;
                mode = 0;
                variant = 0;
                break;
            case 1:
                next = 5;
                mode = 1;
                variant = 1;
                break;
            case 2:
                next = 0xA;
                mode = 2;
                variant = 3;
                break;
            case 3:
                next = 8;
                mode = 3;
                variant = 2;
                break;
            }

            kind = game_progress[*(int *)(config + 0x7C) + 0x328];
            for (i = 0; i < 7; i++) {
                void *descriptor =
                    *(void **)(menu_screen_table.nodes_10[variant * 7 + 0x33 + i]->payload_24 + 0xBC);

                switch (mode) {
                case 0:
                case 1:
                    command_list_entry_init(descriptor, kind, i - 1, mode, 0);
                    break;
                case 2:
                case 3:
                    command_list_entry_init(descriptor, kind, i - 1, mode, 0);
                    break;
                }
            }

            field_menu_screen = next;
            menu_screen_table.state_2F4[next] = 0;
            field_menu_select_screen_record(next);
        } else if (menu_input_fires(menu_pad_index, 2) ||
                   menu_input_fires(menu_pad_index, 1)) {
            field_menu_release_node_boxes();
            switch (*(int *)(state + 0x04)) {
            case 0:
                next = 7;
                mode = 0;
                variant = 0;
                break;
            case 1:
                next = 5;
                mode = 1;
                variant = 1;
                break;
            case 2:
                next = 0xA;
                mode = 2;
                variant = 3;
                break;
            case 3:
                next = 8;
                mode = 3;
                variant = 2;
                break;
            }

            kind = game_progress[*(int *)(config + 0x7C) + 0x328];
            for (i = 0; i < 7; i++) {
                void *descriptor =
                    *(void **)(menu_screen_table.nodes_10[variant * 7 + 0x33 + i]->payload_24 + 0xBC);

                switch (mode) {
                case 0:
                case 1:
                    command_list_entry_init(descriptor, kind, i - 1, mode, 0);
                    break;
                case 2:
                case 3:
                    command_list_entry_init(descriptor, kind, i - 1, mode, 0);
                    break;
                }
            }

            field_menu_screen = next;
            menu_screen_table.state_2F4[next] = 0;
            field_menu_select_screen_record(next);
        }
        break;
    }
    case 24:
        character_screen_close_confirm_rows();
        global->state_2F4[3] = 19;
        break;
    case 19:
        if (field_menu_any_node_box_busy() == 0) {
            menu_screen_table.state_2F4[1] = 0;
            field_menu_screen = 1;
            field_menu_select_screen_record(1);
        } else if (menu_input_fires(menu_pad_index, 2) ||
                   menu_input_fires(menu_pad_index, 1)) {
            field_menu_release_node_boxes();
            menu_screen_table.state_2F4[1] = 0;
            field_menu_screen = 1;
            field_menu_select_screen_record(1);
        }
        break;
    }

    return 0;
}
