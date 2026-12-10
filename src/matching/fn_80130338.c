typedef unsigned char u8;

typedef struct Fn80130338State {
    unsigned char pad[0x24];
    u8 *bytes;
} Fn80130338State;

extern Fn80130338State *ship_rank_panel;

/* Set the panel payload's mode byte +1 (the byte ship_rank_panel_run switches on). */
void ship_rank_panel_set_mode(u8 value) {
    Fn80130338State *state = ship_rank_panel;

    if (state != 0) {
        state->bytes[1] = value;
    }
}
