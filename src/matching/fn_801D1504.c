extern int disc_error_latch;

/* Returns the disc-error latch that disc_error_message_for_status sets. */
int disc_error_read_latch(void) {
    return disc_error_latch;
}
