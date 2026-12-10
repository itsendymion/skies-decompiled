extern void draw_context_fill_defaults(int mode, int value);

/*
 * Initialises a 0x28-byte render-state record in mode 1 (flag 0x800).
 * The only caller passes the record field_draw_context, although the parameter
 * is declared int.
 */
void draw_context_init_mode1(int value) {
    draw_context_fill_defaults(1, value);
}
