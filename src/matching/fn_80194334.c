typedef signed char s8;

extern int lbl_80347144;
extern s8 lbl_80347148;

extern unsigned int fn_80237328(void);

/*
 * Seeds the sound-mode option from SRAM (OSGetSoundMode): stereo -> 0,
 * mono -> 1, in both the mode word and display byte 0.
 */
void field_menu_seed_sound_mode(void) {
    if (fn_80237328() == 1) {
        /* lbl_80347148 is byte 0 of the s8[4] option display array. */
        lbl_80347148 = 0;
        lbl_80347144 = 0;
    } else {
        lbl_80347148 = 1;
        lbl_80347144 = 1;
    }
}
