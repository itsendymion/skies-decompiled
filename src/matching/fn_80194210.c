extern char menu_page_records[];
extern char event_flag_bits[];

/*
 * Option-apply handler, settings_option_apply entry 1: chosen value 0 clears game
 * flag 0x443 (word 0x22 bit 3), anything else sets it.
 */
void settings_apply_option1(void) {
    if (*(int *)(menu_page_records + 0x8B4) == 0) {
        *(unsigned int *)(event_flag_bits + 0x88) &= ~0x8;
        return;
    }

    *(unsigned int *)(event_flag_bits + 0x88) |= 0x8;
}
