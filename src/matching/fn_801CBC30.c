typedef signed int s32;
typedef float f32;

extern f32 idle_dimmer_rate;
extern f32 idle_dimmer_level;
extern s32 idle_dimmer_frames;
extern s32 idle_dimmer_disabled;
extern void *task_layer0;
extern s32 main_mode;
extern f32 lbl_8034BCE0;
extern f32 lbl_8034BCE4;

void idle_dimmer_task(void);
void fade_reset_to_black(void);
void *task_create_after_parent(void *arg0, void (*arg1)(void));

/*
 * Restarts the fade system; in main modes 6 and 7 it first resets the
 * idle dimmer and spawns its task idle_dimmer_task.
 */
void fade_restart_with_idle_dimmer(void) {
    if (main_mode == 6 || main_mode == 7) {
        s32 zero = 0;

        idle_dimmer_disabled = zero;
        idle_dimmer_frames = zero;
        idle_dimmer_level = lbl_8034BCE0;
        /* Level 0.0f; the dim rate is 30.0f. */
        idle_dimmer_rate = lbl_8034BCE4;
        task_create_after_parent(task_layer0, idle_dimmer_task);
    }

    fade_reset_to_black();
}
