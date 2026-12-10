extern void *ship_multi_se_state;
extern void arena_free_list0_clone(void *);

/*
 * Frees the ship-battle sound bank state (the pointer is left dangling).
 */
void ship_sound_bank_free_state(void) {
    arena_free_list0_clone(ship_multi_se_state);
}
