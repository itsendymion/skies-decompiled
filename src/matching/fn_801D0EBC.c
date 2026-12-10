extern int deferred_sorting_on;
extern int deferred_depth_key_mode;

/*
 * Selects depth-key mode 2 (constant near key, so objects draw last in
 * the back-to-front lists) while deferred sorting is enabled.
 */
void deferred_sort_as_nearest(void) {
    if (deferred_sorting_on != 0) {
        deferred_depth_key_mode = 2;
    }
}
