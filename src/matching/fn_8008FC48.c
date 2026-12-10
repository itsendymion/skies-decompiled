extern int manship_record_new;

/* Returns the flag manship_record_load sets to 1 when it allocated a new ship
   record and to 0 when it loaded an existing one. */
int manship_record_was_new(void) {
    return manship_record_new;
}
