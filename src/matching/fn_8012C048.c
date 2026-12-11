typedef unsigned char u8;

typedef struct ShipFadeOverlaySetStateState {
    unsigned char pad[0x24];
    u8 *bytes;
} ShipFadeOverlaySetStateState;

extern ShipFadeOverlaySetStateState *ship_fade_overlay;

/* Sets the fade overlay state (payload byte 1 of ship_fade_overlay), read by
 * ship_fade_state_update: 18 fade in to 0.4, 22 fade out and hide. */
void ship_fade_overlay_set_state(u8 value) {
    ShipFadeOverlaySetStateState *state = ship_fade_overlay;

    if (state != 0) {
        state->bytes[1] = value;
    }
}
