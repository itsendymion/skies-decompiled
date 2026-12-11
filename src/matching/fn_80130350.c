typedef unsigned char u8;

typedef struct ShipRankPanelSetByte0State {
    unsigned char pad[0x24];
    u8 *bytes;
} ShipRankPanelSetByte0State;

extern ShipRankPanelSetByte0State *ship_rank_panel;

/* Set the panel payload's byte 0: 1 hides the panel, 0 lets ship_rank_panel_run
   draw it. */
void ship_rank_panel_set_byte0(u8 value) {
    ShipRankPanelSetByte0State *state = ship_rank_panel;

    if (state != 0) {
        state->bytes[0] = value;
    }
}
