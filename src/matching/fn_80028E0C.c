extern int party_gauge_animator[6];

/*
 * Requests a snap of the HUD gauge animation: state 1 (running) -> 2,
 * which battle_gauge_animate_value handles by settling the display on the current value.
 */
void battle_gauge_request_snap(void) {
    if (party_gauge_animator[0] == 1) {
        party_gauge_animator[0] = 2;
    }
}
