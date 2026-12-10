typedef unsigned int u32;

extern char arena_list_heads[];
extern u32 heap_best_fit;
extern u32 *arena_resize_tracked(void *arena, void *value, u32 size, int mode);
extern u32 *arena_allocate_node(void *arena, int tag, int value, u32 size);

u32 *arena_allocate_or_resize_list0(void *value, u32 size) {
    u32 *result;

    if (value != 0) {
        return arena_resize_tracked(arena_list_heads, value, size, 0);
    }

    if (size == 0) {
        size = 0x20;
    }
    heap_best_fit = 1;
    result = arena_allocate_node(arena_list_heads, -1, 1, size);
    result[-4] = 0;
    heap_best_fit = 0;
    return result;
}
