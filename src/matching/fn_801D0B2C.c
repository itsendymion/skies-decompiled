extern int scene_render_flags_extra;

/*
 * Clears the extra render-flag word that render_flags_for_request ORs into requests
 * whose value fits in the low byte.
 */
void render_flags_clear_extra(void) {
    scene_render_flags_extra = 0;
}
