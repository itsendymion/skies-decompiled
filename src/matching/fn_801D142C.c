extern unsigned char draw_alpha_threshold;

/* Sets the alpha threshold byte used by the 0x8000-flag draw path. */
void deferred_set_alpha_threshold(unsigned char arg0) {
    draw_alpha_threshold = arg0;
}
