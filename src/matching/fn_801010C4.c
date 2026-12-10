extern int encounter_start_kind;

/* Returns the mode word encounter_start_kind (2 selects per-area sound banks). */
int sound_bank_mode_get(void) {
    return encounter_start_kind;
}
