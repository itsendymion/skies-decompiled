typedef unsigned char u8;

typedef struct Fn8012F72CState {
    unsigned char pad[0x24];
    u8 *bytes;
} Fn8012F72CState;

extern Fn8012F72CState *ship_party_panel;

/* Sets the party slot panel's hidden flag (payload +0) when the task exists. */
void ship_party_panel_set_hidden(u8 value) {
    Fn8012F72CState *state = ship_party_panel;

    if (state != 0) {
        state->bytes[0] = value;
    }
}
