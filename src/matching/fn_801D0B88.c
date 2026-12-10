extern int deferred_arena_exists;
extern int deferred_arena_size;
extern int deferred_arena_used;

/*
 * Returns the free bytes of the display-list arena (size 0x16FE00 minus
 * the used total), or 0 when the arena was not allocated.
 */
int deferred_arena_free_bytes(void) {
    int result = 0;

    if (deferred_arena_exists != 0) {
        result = deferred_arena_size - deferred_arena_used;
    }

    return result;
}
