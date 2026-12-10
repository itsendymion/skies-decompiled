typedef signed int s32;

extern void *arena_allocate_list0(s32 size);

/*
 * Allocates an array of `count` null pointers from the fixed arena; returns
 * null for count <= 0 or allocation failure. Drained by menu_release_route_tasks.
 */
void **menu_allocate_pointer_array(s32 count) {
    void **items;
    s32 i;

    items = 0;
    if (count > 0) {
        items = arena_allocate_list0(count * (s32)sizeof(void *));
        if (items != 0) {
            for (i = 0; i < count; i++) {
                items[i] = 0;
            }
        }
    }

    return items;
}
