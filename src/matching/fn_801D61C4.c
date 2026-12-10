extern unsigned char static_frame_table[];
extern void arena_free_list2(void* object);

/*
 * Frees an object (arena_free_list2) unless it is the static default object
 * static_frame_table.
 */
void sprite_frame_table_free(void* object) {
    if (object != static_frame_table) {
        arena_free_list2(object);
    }
}
