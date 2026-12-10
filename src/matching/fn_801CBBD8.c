typedef float f32;

extern f32 lbl_8034BCEC;
extern int fade_overlay_shown;
extern int screen_fading;
extern f32 fade_level;
extern int fade_toward_black;

/*
 * Sets the fade overlay to full black immediately: direction 1, level
 * 1.0, not in progress, overlay active.
 */
void fade_set_black_now(void) {
    f32 value = lbl_8034BCEC;

    fade_toward_black = 1;
    fade_level = value;
    screen_fading = 0;
    fade_overlay_shown = 1;
}
