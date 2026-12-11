typedef unsigned char u8;

typedef struct ShipMenuPanelSetHiddenState {
    unsigned char pad[0x24];
    u8 *bytes;
} ShipMenuPanelSetHiddenState;

extern ShipMenuPanelSetHiddenState *ship_menu_panel;

/* Set the menu-panel byte 0: 1 hides it, 0 lets ship_results_panel_task draw it. */
void ship_menu_panel_set_hidden(u8 value) {
    ShipMenuPanelSetHiddenState *state = ship_menu_panel;

    if (state != 0) {
        state->bytes[0] = value;
    }
}
