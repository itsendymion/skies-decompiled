typedef unsigned int u32;

extern char arena_list_heads[];
extern char arena_free_list0_clone_message[];
extern void debug_print_compiled_out(const char *format, ...);
extern void arena_free_tracked(void *arena, void *value);

void arena_free_list0_clone(void *value) {
    if (value != 0) {
        if (((u32 *)value)[-4] != 0) {
            debug_print_compiled_out(arena_free_list0_clone_message, value);
        }
        arena_free_tracked(arena_list_heads, value);
    }
}
