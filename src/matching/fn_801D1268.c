extern int deferred_arena_exists;
extern unsigned int scene_render_flags;

extern void deferred_reset_arena(void);

/*
 * Per-frame reset: restores the render-flag word to 0x80000 (no
 * override) and empties the display-list arena and its sort lists.
 */
void deferred_frame_reset(void) {
    if (deferred_arena_exists != 0) {
        scene_render_flags = 0x80000;
        deferred_reset_arena();
    }
}
