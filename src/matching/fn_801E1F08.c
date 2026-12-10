extern int arena_list_heads[];
extern int heap_best_fit;
extern int arena_fallback_heap_active;
extern int arena_fallback_taken;
extern int lbl_803476F4;
extern int lbl_803476F8;
extern int arena_byte_total;
extern int arena_list2_live_count;

/*
 * Full arena reset: list heads, byte total, list-2 live count
 * (arena_list2_live_count) and allocator state heap_best_fit..EC. Called by game_reset_every_system.
 */
void arena_reset(void) {
    int zero = 0;

    arena_list_heads[0] = zero;
    lbl_803476F8 = zero;
    arena_list_heads[1] = zero;
    arena_list_heads[2] = zero;
    lbl_803476F4 = zero;
    arena_byte_total = zero;
    arena_list2_live_count = zero;
    arena_fallback_heap_active = zero;
    arena_fallback_taken = zero;
    heap_best_fit = zero;
}
