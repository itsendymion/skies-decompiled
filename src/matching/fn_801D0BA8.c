extern int deferred_arena_exists;
extern int deferred_cursor;

/*
 * Returns the display-list arena cursor, or 0 when the arena was not
 * allocated.
 */
int deferred_arena_cursor(void) {
    int result = 0;

    if (deferred_arena_exists != 0) {
        result = deferred_cursor;
    }

    return result;
}
