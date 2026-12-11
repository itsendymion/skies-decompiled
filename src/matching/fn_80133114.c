typedef unsigned char u8;

typedef struct ShipMenuPanelSetStepState {
    unsigned char pad[0x24];
    u8 *bytes;
} ShipMenuPanelSetStepState;

extern ShipMenuPanelSetStepState *ship_menu_panel;

/* Set the menu-panel step byte +1 (0x11 makes ship_results_panel_task run ship_results_panel_swap_headers). */
void ship_menu_panel_set_step(u8 value) {
    ShipMenuPanelSetStepState *state = ship_menu_panel;

    if (state != 0) {
        state->bytes[1] = value;
    }
}
