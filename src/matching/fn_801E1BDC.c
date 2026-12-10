typedef unsigned int u32;

extern char arena_list_heads[];
extern u32 arena_list2_live_count;
extern u32 *arena_allocate_node(void *arena, int tag, int value, u32 size);

u32 *arena_allocate_list2(u32 size) {
    u32 *result;

    if (size == 0) {
        size = 0x20;
    }

    result = arena_allocate_node(arena_list_heads + 8, -1, 0, size);
    result[-4] = 2;
    arena_list2_live_count++;
    return result;
}
