extern int deferred_arena_exists;
extern int deferred_arena_peak_used;
extern int deferred_arena_used;
extern int deferred_cursor;
extern int deferred_arena_base;

/*
 * Commits `size` bytes of the deferred display-list arena after a list
 * was recorded at the cursor: advances the used total and the cursor and
 * raises the high-water mark. No check against the arena size.
 */
void deferred_arena_advance(int arg0) {
    if (deferred_arena_exists != 0) {
        /* used total; the cursor is base + total */
        int cursor = deferred_arena_used + arg0;

        deferred_arena_used = cursor;
        deferred_cursor = deferred_arena_base + cursor;
        if (deferred_arena_peak_used < cursor) {
            deferred_arena_peak_used = cursor;
        }
    }
}
