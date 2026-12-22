typedef signed int s32;

extern s32 card_format_state;

/* Resets the memory-card format state machine (memory_card_format_step) to state 0. */
void memory_card_reset_format_state(void) {
    card_format_state = 0;
}
