typedef signed int s32;

extern s32 idle_dimmer_frames;

/*
 * Resets the idle-dim frame counter used by idle_dimmer_task.
 */
void idle_dimmer_reset_counter(void) {
    idle_dimmer_frames = 0;
}
