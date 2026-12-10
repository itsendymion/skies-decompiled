extern void draw_context_fill_defaults(int mode, void *record);

/*
 * Initialises a 0x28-byte render-state record in mode 0 (flag 0x4).
 */
void draw_context_init_default(void *record) {
    draw_context_fill_defaults(0, record);
}
