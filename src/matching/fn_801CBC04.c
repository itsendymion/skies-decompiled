typedef signed int s32;

extern s32 fade_quad_count;

/*
 * Discards the queued overlay quads (queue fade_quads).
 */
void fade_discard_overlay_quads(void) {
    fade_quad_count = 0;
}
