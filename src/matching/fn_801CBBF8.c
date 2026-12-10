typedef signed int s32;

extern s32 fade_task_kill_requested;

/*
 * Requests that the fade task fade_task set flag 0x40 on its task
 * object every step (cleared again by fade_reset_to_black).
 */
void fade_request_step_flag(void) {
    fade_task_kill_requested = 1;
}
