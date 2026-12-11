typedef unsigned char u8;

typedef struct ShipMenuPanelSetByte02State {
    unsigned char pad[0x24];
    u8 *bytes;
} ShipMenuPanelSetByte02State;

extern ShipMenuPanelSetByte02State *ship_menu_panel;

/* Set menu-panel payload byte +2. */
void ship_menu_panel_set_byte_02(u8 value) {
    ShipMenuPanelSetByte02State *state = ship_menu_panel;

    if (state != 0) {
        state->bytes[2] = value;
    }
}
