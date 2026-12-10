extern int arena_list_heads[];
extern int lbl_803476F4;
extern int lbl_803476F8;
extern int arena_byte_total;

/*
 * Shutdown clear of the three arena list heads (arena_list_heads[0..2]) and the
 * arena byte total arena_byte_total; arena_reset is the full reset.
 */
void arena_clear_list_heads(void) {
    int zero = 0;

    arena_list_heads[0] = zero;
    lbl_803476F8 = zero;
    arena_list_heads[1] = zero;
    arena_list_heads[2] = zero;
    lbl_803476F4 = zero;
    arena_byte_total = zero;
}
