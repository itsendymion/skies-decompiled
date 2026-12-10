extern int lbl_80347144;

extern void fn_8026DEB8(int);
extern void fn_802373A8(int);

/*
 * Applies the sound-mode word to MusyX (sndOutputMode) and to the SRAM
 * setting (OSSetSoundMode): 0 selects stereo, non-zero mono.
 */
void field_menu_apply_sound_mode(void) {
    fn_8026DEB8(lbl_80347144 == 0);
    fn_802373A8(lbl_80347144 == 0);
}
