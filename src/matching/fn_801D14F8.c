extern int disc_error_latch;

/* Clears the disc-error latch that disc_error_message_for_status sets. */
void disc_error_clear_latch(void) {
    disc_error_latch = 0;
}
