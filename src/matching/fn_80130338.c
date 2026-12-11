typedef unsigned char u8;

typedef struct ShipRankPanelSetModeState {
    unsigned char pad[0x24];
    u8 *bytes;
} ShipRankPanelSetModeState;

extern ShipRankPanelSetModeState *ship_rank_panel;

/* Set the panel payload's mode byte +1 (the byte ship_rank_panel_run switches on). */
void ship_rank_panel_set_mode(u8 value) {
    ShipRankPanelSetModeState *state = ship_rank_panel;

    if (state != 0) {
        state->bytes[1] = value;
    }
}
