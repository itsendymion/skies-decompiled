typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;

extern char menu_screen_table[];
extern char game_progress[];
extern char script_byte_variables[];

extern void field_menu_create_node_32(void);
extern void field_menu_create_nodes_95_96(void);
extern void field_menu_create_nodes_6a_6b(void);
extern void field_menu_create_nodes_68_69(s32 arg0);
extern void field_menu_create_node_5f(void);
extern void field_menu_create_node_60(void);
extern void field_menu_build_party_panel_grid(s32 arg0);
extern void field_menu_create_nodes_5d_5e(s32 arg0);
extern void field_menu_create_nodes_5a_5c(s32 arg0);
extern void field_menu_create_node_61_67(s32 arg0);
extern void field_menu_create_nodes_41_47(s32 arg0);
extern void field_menu_create_nodes_48_4e(s32 arg0);
extern void field_menu_create_nodes_3a_40(s32 arg0);
extern void field_menu_create_nodes_33_39(s32 arg0);
extern void field_menu_create_nodes_91_94(void);
extern void field_menu_create_nodes_89_8c_97_9a(void);
extern void field_menu_create_nodes_87_88_8d_90(void);
extern void field_menu_create_nodes_83_86(void);
extern void field_menu_create_node_82(void);
extern void field_menu_create_nodes_9b_9c(void);
extern void field_menu_create_counter_nodes(void);
extern void field_menu_create_nodes_1a_1d(void);
extern void field_menu_create_nodes_1f_22(void);
extern void field_menu_create_member_status_panels(void);
extern void field_menu_create_nodes_4f_55(s32 arg0);
extern void field_menu_create_nodes_78_79(void);
extern void field_menu_create_nodes_7a_81(void);
extern void field_menu_create_nodes_6c_77(void);
extern void field_menu_create_node_4(void);
extern void field_menu_create_member_nodes(void);

/* Builds the field-menu node set: clears the 157 node slots, then runs the
 * node builders in a fixed order, some only outside ship-index states
 * 0-4/12 when party slot 0 holds member 0.
 */
void field_menu_build_node_set(void) {
    s32 i;
    s32 state;
    s32 enabled;

    for (i = 0; i < 0x9D; i++) {
        *(u32 *)(menu_screen_table + 0x10 + i * 4) = 0;
    }

    field_menu_create_member_nodes();
    field_menu_create_member_status_panels();
    field_menu_create_nodes_1a_1d();
    field_menu_create_counter_nodes();
    field_menu_create_nodes_1f_22();
    field_menu_create_nodes_9b_9c();
    field_menu_create_nodes_68_69(0);
    field_menu_create_nodes_6a_6b();
    field_menu_create_nodes_95_96();
    field_menu_build_party_panel_grid(0);
    field_menu_create_node_32();
    field_menu_create_nodes_5a_5c(0);
    field_menu_create_nodes_5d_5e(0);
    field_menu_create_node_5f();

    /* index into the 17-entry ship table bridge_ship_records */
    state = *(s8 *)(script_byte_variables + 6);
    switch (state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 12:
        enabled = 0;
        break;
    default:
        /* first party slot's member byte */
        if (*(s8 *)(game_progress + 0x328) != 0) {
            enabled = 0;
        } else {
            enabled = 1;
        }
        break;
    }

    if (enabled != 0) {
        field_menu_create_node_4();
        field_menu_create_nodes_78_79();
        field_menu_create_nodes_6c_77();
        field_menu_create_nodes_7a_81();
    }

    field_menu_create_nodes_33_39(0);
    field_menu_create_nodes_3a_40(0);
    field_menu_create_nodes_48_4e(0);
    field_menu_create_nodes_41_47(0);

    state = *(s8 *)(script_byte_variables + 6);
    switch (state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 12:
        enabled = 0;
        break;
    default:
        if (*(s8 *)(game_progress + 0x328) != 0) {
            enabled = 0;
        } else {
            enabled = 1;
        }
        break;
    }

    if (enabled != 0) {
        field_menu_create_nodes_4f_55(0);
    }

    field_menu_create_node_61_67(0x61);
    field_menu_create_node_61_67(0x62);
    field_menu_create_node_61_67(0x64);
    field_menu_create_node_61_67(0x63);
    field_menu_create_node_61_67(0x65);
    field_menu_create_node_61_67(0x66);
    field_menu_create_node_61_67(0x67);
    field_menu_create_nodes_83_86();
    field_menu_create_node_82();
    field_menu_create_nodes_87_88_8d_90();
    field_menu_create_nodes_89_8c_97_9a();
    field_menu_create_nodes_91_94();
    field_menu_create_node_60();
}
