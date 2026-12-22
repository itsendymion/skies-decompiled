extern char menu_page_records[];
extern char event_flag_bits[];

/*
 * Option-apply handler, settings_option_apply entry 3: chosen value 0 sets game
 * flag 0x445 (word 0x22 bit 5), anything else clears it.
 */
void settings_apply_option3(void) {
    /* +0x8B4: the value chosen for the current option row. */
    if (*(int *)(menu_page_records + 0x8B4) == 0) {
        *(unsigned int *)(event_flag_bits + 0x88) |= 0x20;
        return;
    }

    *(unsigned int *)(event_flag_bits + 0x88) &= ~0x20;
}
