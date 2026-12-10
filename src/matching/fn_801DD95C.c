void arena_free_list0_clone(void *arg0);

/*
 * Releases an arena allocation (arena_free_list0_clone) when non-null; twin of
 * sprite_arena_release.
 */
void texture_slot_free_allocation(void *arg0) {
    if (arg0 != 0) {
        arena_free_list0_clone(arg0);
    }
}
