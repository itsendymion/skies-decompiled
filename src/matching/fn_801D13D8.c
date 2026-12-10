extern int deferred_arena_exists;
extern void *deferred_node_pool;
extern void *deferred_arena_base;
extern int deferred_heap;

extern void heap_free(int heap_index, void *ptr);

/*
 * Frees the display-list arena and its 0x4000-byte node pool to heap
 * deferred_heap and marks the arena absent (pointers are left as is).
 */
void deferred_free_arena(void) {
    if (deferred_arena_exists != 0) {
        deferred_arena_exists = 0;
        heap_free(deferred_heap, deferred_arena_base);
        heap_free(deferred_heap, deferred_node_pool);
    }
}
