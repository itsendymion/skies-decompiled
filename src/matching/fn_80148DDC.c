extern void* ship_scene_buffer;
extern void arena_free_list0_clone(void* object);

/*
 * Frees the ship_scene_buffer buffer (allocated by ship_route_scene_reset_globals); the pointer
 * is left dangling.
 */
void ship_route_entries_free(void) {
    if (ship_scene_buffer != 0) {
        arena_free_list0_clone(ship_scene_buffer);
    }
}
