typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern s32 deferred_arena_exists;
extern s32 deferred_sorting_on;
extern u32 deferred_arena_size;
extern s16 deferred_nodes_used;
extern u32 deferred_arena_used;
extern f32 lbl_8034BD1C;

extern void deferred_register_list(s32 category, f32 value);

void deferred_file_last_list(s32 category, f32 value) {
    if (deferred_nodes_used < 0x400) {
        u32 arena_end = deferred_arena_size;
        u32 arena_cursor = deferred_arena_used;

        if (arena_end > arena_cursor &&
            deferred_arena_exists != 0 &&
            deferred_sorting_on != 0) {
            deferred_register_list(category, lbl_8034BD1C + value);
        }
    }
}
