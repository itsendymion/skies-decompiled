typedef int s32;
typedef float f32;

extern f32 lbl_8034BCE0;
extern s32 fade_overlay_shown;
extern s32 screen_fading;
extern f32 fade_level;
extern s32 fade_toward_black;

/*
 * Clears the fade overlay immediately: direction 0, level 0.0 and both
 * fade flags (screen_fading in progress, fade_overlay_shown active) cleared.
 */
void fade_clear_now(void) {
    f32 value = lbl_8034BCE0;
    s32 zero = 0;

    fade_toward_black = zero;
    fade_level = value;
    screen_fading = zero;
    fade_overlay_shown = zero;
}
