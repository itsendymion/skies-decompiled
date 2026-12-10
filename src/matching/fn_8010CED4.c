typedef signed short s16;
typedef int s32;

extern s16 dialog_window_state;

/*
 * Return 1 while the dialog window is showing: mirrored dialog state
 * dialog_window_state in 2..7 (fade-in through fade-out of message_window_task_step).
 */
s32 message_window_is_showing(void) {
    s16 value = dialog_window_state;

    if (value >= 2 && value < 8) {
        return 1;
    }

    return 0;
}
