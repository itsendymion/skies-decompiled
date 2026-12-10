typedef signed int s32;
typedef float f32;

extern f32 fade_steps;
extern s32 fade_toward_black;

/*
 * Starts a fade from black: the fade task fade_task lowers the overlay
 * level to 0 over about duration - 1 steps.
 */
void fade_start_from_black(f32 value) {
    fade_steps = value;
    fade_toward_black = 0;
}
