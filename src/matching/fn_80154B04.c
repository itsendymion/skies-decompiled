extern void* ship_combo_queue;
extern void arena_free_list0_clone(void* object);

/* Frees the timed-entry queue state and clears its pointer. */
void ship_timed_queue_free(void) {
    if (ship_combo_queue != 0) {
        arena_free_list0_clone(ship_combo_queue);
        ship_combo_queue = 0;
    }
}
