extern int disc_error_show_until_recovered(void);
extern int disc_error_message_for_status(void);
extern int sound_bank_complete_load(void);

/* Drain pending stream loads: pump disc_error_show_until_recovered until sound_bank_complete_load reports no
 * pending loader. The wait has no timeout. */
void sound_track_wait_loads(void) {
    while (sound_bank_complete_load() != 0) {
        if (disc_error_message_for_status() != -1) {
            disc_error_show_until_recovered();
        }
    }
}
