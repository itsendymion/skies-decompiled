typedef unsigned char u8;

typedef struct Fn8002903CState {
    u8 pad0[0x19];
    u8 state;
} Fn8002903CState;

extern Fn8002903CState *party_gauge_hud_task;

void battle_portrait_request_shutdown(void);

/*
 * Requests shutdown of the HUD gauge task (state 3) and the party
 * portrait task. Does nothing when the gauge task does not exist.
 */
void battle_gauge_request_shutdown(void) {
    Fn8002903CState *state = party_gauge_hud_task;

    if (state != 0) {
        state->state = 3;
        battle_portrait_request_shutdown();
    }
}
