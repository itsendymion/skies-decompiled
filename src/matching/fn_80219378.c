extern int disc_error_show_until_recovered(void);
extern int disc_error_message_for_status(void);
extern void sound_track_load_stream(char *path, int mode);
extern int sound_bank_complete_load(void);

void sound_bank_load_and_wait(char *path) {
    sound_track_load_stream(path, 0);

    while (sound_bank_complete_load() != 0) {
        if (disc_error_message_for_status() != -1) {
            disc_error_show_until_recovered();
        }
    }
}
