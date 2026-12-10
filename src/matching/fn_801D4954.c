extern void arena_free_list0_clone(void* allocation);

/* Releases an arena allocation (arena_free_list0_clone) when non-null. */
void sprite_arena_release(void* allocation) {
    if (allocation != 0) {
        arena_free_list0_clone(allocation);
    }
}
