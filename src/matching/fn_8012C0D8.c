typedef unsigned char u8;

typedef struct ShipFadeOverlayTaskState {
    u8 pad[0x18];
    u8 flags;
    u8 state;
} ShipFadeOverlayTaskState;

extern int ship_fade_state_update(void);

/* Fade overlay task callback: init -> 1, per-frame ship_fade_state_update in state 1,
 * state 2 (set by ship_fade_overlay_request_shutdown) -> 0xFF -> finished flag 0x40. */
void ship_fade_overlay_task(ShipFadeOverlayTaskState *state) {
    switch (state->state) {
        case 0:
        case 0xfe:
            state->state = 1;
            break;
        case 1:
            /* ship_fade_state_update always returns 1, so only ship_fade_overlay_request_shutdown ends state 1. */
            if (ship_fade_state_update() == 0) {
                state->state = 2;
            }
            break;
        case 2:
            state->state = 0xff;
            break;
        case 0xff:
            /* 0x40: flag the task scheduler tests (task finished). */
            state->flags = state->flags | 0x40;
            break;
    }
}
