extern int deferred_arena_exists;
extern int deferred_sorting_on;

/*
 * Enables deferred sorting exactly when the display-list arena exists
 * and returns that flag.
 */
int deferred_enable_sorting(void) {
    int value = deferred_arena_exists;
    /* (-v | v) >> 31 is v != 0 */
    int result = (unsigned int)(-value | value) >> 31;

    deferred_sorting_on = result;
    return result;
}
