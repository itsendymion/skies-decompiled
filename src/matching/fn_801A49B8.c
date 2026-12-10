extern void* heap_current_index;
extern void heap_free(void* state, int value);

/* DS-cache release callback for the resident save-menu files: frees the
 * block to heap heap_current_index.
 */
void save_menu_release_resident_callback(int value) {
    heap_free(heap_current_index, value);
}
