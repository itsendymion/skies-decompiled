extern int ship_cut_in_started;
extern void ship_battle_create_table(void* object);

/*
 * Clears the cut-in start flag ship_cut_in_started and allocates the shared
 * battle state through ship_battle_create_table.
 */
void ship_battle_allocate_state(void* object) {
    ship_cut_in_started = 0;
    ship_battle_create_table(object);
}
