typedef unsigned char u8;

typedef struct ShipMenuPanelSetByte04State {
    unsigned char pad[0x24];
    u8 *bytes;
} ShipMenuPanelSetByte04State;

extern ShipMenuPanelSetByte04State *ship_menu_panel;

/* Set menu-panel payload byte +4. */
void ship_menu_panel_set_byte_04(u8 value) {
    ShipMenuPanelSetByte04State *state = ship_menu_panel;

    if (state != 0) {
        state->bytes[4] = value;
    }
}
