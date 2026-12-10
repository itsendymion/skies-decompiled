typedef unsigned char u8;

typedef struct Fn801330E4State {
    unsigned char pad[0x24];
    u8 *bytes;
} Fn801330E4State;

extern Fn801330E4State *ship_menu_panel;

/* Set menu-panel payload byte +4. */
void ship_menu_panel_set_byte_04(u8 value) {
    Fn801330E4State *state = ship_menu_panel;

    if (state != 0) {
        state->bytes[4] = value;
    }
}
