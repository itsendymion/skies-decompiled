typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern f32 lbl_8034C654;
extern s32 screen_fading;

extern void fade_start_from_black(f32 value);
extern void fade_start_to_black(f32 value);
extern void fade_set_black_now(void);
extern void task_run_scheduler_pass(void);

/* Per-frame fade helper for the front-end screens: fade in from black,
 * hold until *counter exceeds limit, fade out; returns 1 once the fade-out
 * has finished (and on every later call), else 0. */
s32 title_front_fade_screen(s32* state, u32* counter, u32 limit) {
    s32 result;
    s32 current;

    result = 0;
    current = *state;

    switch (current) {
    case 0: /* start: full black, then fade in (15.0) */
        *state = current + 1;
        fade_set_black_now();
        fade_start_from_black(lbl_8034C654);
        break;
    case 1: /* wait for the fade-in to finish */
        if (screen_fading != 1) {
            *state = current + 1;
        }
        break;
    case 2: /* hold for limit frames, then fade out */
        *counter = *counter + 1;
        if (*counter > limit) {
            {
                s32 next;
                f32 value;

                next = *state;
                value = lbl_8034C654;
                *state = next + 1;
                fade_start_to_black(value);
            }
        }
        break;
    case 3: /* done once the fade-out has finished */
        if (screen_fading != 1) {
            result = 1;
        }
        break;
    }

    task_run_scheduler_pass();
    return result;
}
