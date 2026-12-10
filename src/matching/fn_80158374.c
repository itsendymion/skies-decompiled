extern void arena_free_list0_clone(void* handle);

/*
 * Frees an emitter state allocated by ship_emitter_allocate.
 */
#pragma optimize_for_size on
void ship_emitter_free(void* handle) {
    arena_free_list0_clone(handle);
}
#pragma optimize_for_size reset
