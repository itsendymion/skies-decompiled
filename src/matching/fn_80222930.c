extern void collision_list_unlink(void *handle);
extern void arena_free_list0_clone(void *handle);

/* Unlinks a node from the sorted node list and frees it. */
void collision_sorted_node_remove(void *handle) {
    collision_list_unlink(handle);
    arena_free_list0_clone(handle);
}
