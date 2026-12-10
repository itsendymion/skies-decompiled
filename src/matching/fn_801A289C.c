typedef signed int s32;

extern s32 lbl_80347180;

/* Resets the memory-card format state machine (memory_card_format_step) to state 0. */
void memory_card_reset_format_state(void) {
    lbl_80347180 = 0;
}
