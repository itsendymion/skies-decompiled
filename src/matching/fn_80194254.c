extern char menu_page_records[];
extern int sound_mode_setting;

/*
 * Option-apply handler, settings_option_apply entry 0: stores the chosen sound
 * mode (0 = stereo, 1 = mono) for field_menu_apply_sound_mode to apply.
 */
void settings_store_sound_mode(void) {
    sound_mode_setting = *(int *)(menu_page_records + 0x8B4);
}
