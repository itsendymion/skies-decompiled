typedef signed int s32;

extern s32 card_poll_states[2];
extern s32 card_poll_mask;

void memory_card_reset_poll_state(void) {
    card_poll_mask = 0;
    card_poll_states[0] = 1;
    card_poll_states[0] = 1;
}
