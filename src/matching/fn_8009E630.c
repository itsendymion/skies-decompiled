typedef unsigned int u32;

/* Clears word +0 of a task (its callback slot, see slot_list_release_children); the last
 * step of the effect tasks' 0xFF cleanup. */
void effect_task_clear_callback(u32 *arg0) {
    *arg0 = 0;
}
