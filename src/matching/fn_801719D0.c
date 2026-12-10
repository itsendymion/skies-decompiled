typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn801719D0State {
    u32 active;
} Fn801719D0State;

typedef struct Fn801719D0Node {
    u8 pad_00[0x24];
    Fn801719D0State *state_24;
} Fn801719D0Node;

typedef struct Fn801719D0Selection {
    u8 pad_00[0x7C];
    u32 index_7C;
} Fn801719D0Selection;

extern Fn801719D0Node *menu_screen_table[];
extern Fn801719D0Selection menu_page_records;
extern void field_menu_release_node_boxes_and_modes(void);
extern int field_menu_feature_always_on(void);

/*
 * Activates the selected entry node, every node in the active count (from element 4), then the
 * fixed node ranges 0x23..0x26 and 0x27..0x35, and 0x36 when field_menu_feature_always_on reports it.
 */
void character_screen_activate_nodes(void) {
    int i;

    field_menu_release_node_boxes_and_modes();
    menu_screen_table[menu_page_records.index_7C + 4]->state_24->active = 1;
    for (i = 0; i < (s8)*(u8 *)((u8 *)menu_screen_table + 0x0C); i++) {
        menu_screen_table[i + 4]->state_24->active = 1;
    }
    for (i = 0; i < 4; i++) {
        menu_screen_table[i + 0x23]->state_24->active = 1;
    }
    for (i = 0; i < 15; i++) {
        menu_screen_table[i + 0x27]->state_24->active = 1;
    }
    if (field_menu_feature_always_on()) {
        menu_screen_table[0x36]->state_24->active = 1;
    }
}
