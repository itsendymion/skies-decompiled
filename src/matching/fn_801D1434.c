typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

extern u32 deferred_arena_size;
extern int deferred_heap;
extern void *deferred_node_pool;
extern void *deferred_arena_base;
extern s32 deferred_arena_exists;
extern s32 deferred_list_heads[10];
extern s16 deferred_nodes_used;
extern s16 deferred_nodes_peak;
extern s32 deferred_category_count;
extern s32 deferred_arena_peak_used;
extern s32 scene_render_flags;
extern s32 scene_render_flags_extra;
extern u8 draw_alpha_threshold;
extern s32 deferred_sorting_on;

extern void *heap_allocate_zeroed(int heap_index, u32 size);

static inline void fn_801D1434_clear(s32 *table, s32 count)
{
    s32 i;

    for (i = 0; i < count; i++) {
        table[i] = 0;
    }
}

void deferred_setup_arena(void)
{
    deferred_arena_size = 0x16FE00;
    deferred_node_pool = heap_allocate_zeroed(deferred_heap, 0x4000);
    if (deferred_node_pool != 0) {
        deferred_arena_base = heap_allocate_zeroed(deferred_heap, deferred_arena_size);
        if (deferred_arena_base != 0) {
            deferred_arena_exists = 1;
        } else {
            deferred_arena_exists = 0;
        }
    }
    deferred_nodes_used = 0;
    deferred_nodes_peak = 0;
    deferred_category_count = 10;
    fn_801D1434_clear(deferred_list_heads, 10);
    deferred_arena_peak_used = 0;
    scene_render_flags = 0;
    scene_render_flags_extra = 0;
    draw_alpha_threshold = 0x80;
    deferred_sorting_on = 0;
}
