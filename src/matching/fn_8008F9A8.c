extern int battle_next_id;

/* Resets the battle_issue_next_id id counter to 65000. */
void battle_reset_id_counter(void) {
    battle_next_id = 0xFDE8;
}
