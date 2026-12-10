typedef unsigned int u32;

extern char arena_list_heads[];
extern int heap_best_fit;
extern u32 *arena_allocate_node(void *arena, int tag, int value, u32 size);

void *arena_allocate_counted_flagged_list0(int value, u32 size) {
    u32 *result;

    if (size == 0) {
        size = 0x20;
    }

    heap_best_fit = 1;
    result = arena_allocate_node(arena_list_heads, -1, value, size);
    result[-4] = 0;
    heap_best_fit = 0;
    return result;
}
