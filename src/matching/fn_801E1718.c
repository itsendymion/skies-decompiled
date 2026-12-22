typedef unsigned int u32;

extern char arena_list_heads[];
extern char arena_free_list2_message[];
extern u32 arena_list2_live_count;
extern void debug_print_compiled_out(const char *format, ...);
extern void arena_free_tracked(void *arena, void *value);

void arena_free_list2(void *value) {
    if (value != 0) {
        if (((u32 *)value)[-4] != 2) {
            debug_print_compiled_out(arena_free_list2_message, value);
        }
        arena_free_tracked(arena_list_heads + 8, value);
        arena_list2_live_count--;
    }
}
