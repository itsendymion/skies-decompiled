extern int disc_error_show_until_recovered(void);
extern int disc_error_message_for_status(void);
extern void sound_track_load_stream(void* arg0, void* arg1, int arg2);
extern int sound_bank_complete_load(void);

/* Load the named stream track synchronously: submit it through sound_track_load_stream, then
 * pump disc_error_show_until_recovered until no loader is pending. arg2 is not read by the callee. */
void sound_track_load_and_wait(void* arg0, void* arg1, int arg2) {
    sound_track_load_stream(arg0, arg1, arg2);

    while (sound_bank_complete_load() != 0) {
        if (disc_error_message_for_status() != -1) {
            disc_error_show_until_recovered();
        }
    }
}
