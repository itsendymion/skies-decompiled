extern int deferred_sorting_on;
extern int deferred_depth_key_mode;

/*
 * Restores depth-key mode 0 (sort deferred objects by squared camera
 * distance) while deferred sorting is enabled.
 */
void deferred_sort_by_distance(void) {
    if (deferred_sorting_on != 0) {
        deferred_depth_key_mode = 0;
    }
}
