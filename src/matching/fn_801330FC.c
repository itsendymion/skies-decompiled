typedef unsigned char u8;

typedef struct Fn801330FCState {
    unsigned char pad[0x24];
    u8 *bytes;
} Fn801330FCState;

extern Fn801330FCState *ship_menu_panel;

/* Set menu-panel payload byte +2. */
void ship_menu_panel_set_byte_02(u8 value) {
    Fn801330FCState *state = ship_menu_panel;

    if (state != 0) {
        state->bytes[2] = value;
    }
}
