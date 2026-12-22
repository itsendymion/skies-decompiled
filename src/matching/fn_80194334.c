typedef signed char s8;

extern int sound_mode_setting;
extern s8 settings_option_values;

extern unsigned int fn_80237328(void);

/*
 * Seeds the sound-mode option from SRAM (OSGetSoundMode): stereo -> 0,
 * mono -> 1, in both the mode word and display byte 0.
 */
void field_menu_seed_sound_mode(void) {
    if (fn_80237328() == 1) {
        /* settings_option_values is byte 0 of the s8[4] option display array. */
        settings_option_values = 0;
        sound_mode_setting = 0;
    } else {
        settings_option_values = 1;
        sound_mode_setting = 1;
    }
}
