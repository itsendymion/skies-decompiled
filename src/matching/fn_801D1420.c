extern unsigned char draw_alpha_threshold;

/*
 * Resets the alpha threshold byte to its default 0x80 (passed to
 * material_set_draw_parameters as the compare reference in the 0x8000-flag draw path).
 */
void deferred_reset_alpha_threshold(void) {
    draw_alpha_threshold = 0x80;
}
