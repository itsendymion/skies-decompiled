extern char menu_page_records[];
extern int lbl_80347144;

/*
 * Option-apply handler, lbl_802E9428 entry 0: stores the chosen sound
 * mode (0 = stereo, 1 = mono) for field_menu_apply_sound_mode to apply.
 */
void settings_store_sound_mode(void) {
    lbl_80347144 = *(int *)(menu_page_records + 0x8B4);
}
