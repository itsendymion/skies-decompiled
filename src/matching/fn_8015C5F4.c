extern void ship_side_entries_to_table(void);
extern void ship_round_pull_pending_records(void);

void ship_subsystem_update_two_stages(void) {
    ship_side_entries_to_table();
    ship_round_pull_pending_records();
}
