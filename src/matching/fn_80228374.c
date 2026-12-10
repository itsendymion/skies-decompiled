extern void arena_free_list0_clone(void* allocation);

/*
 * Destroys an interpolation set from interp_set_create: clears its active word and
 * frees it.
 */
void interp_set_free(void* allocation) {
    *(unsigned int*)allocation = 0;
    arena_free_list0_clone(allocation);
}
