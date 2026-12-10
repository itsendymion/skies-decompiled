extern int scene_render_flags;

/*
 * Returns the global render-flag word (0x80000 = no override; see
 * render_flags_for_request and deferred_frame_reset).
 */
int render_flags_read_word(void) {
    return scene_render_flags;
}
