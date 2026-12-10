extern int scene_render_flags_extra;

/*
 * Sets the extra render-flag word used by render_flags_for_request (title_leave_with_script_9730
 * passes 0x5000).
 */
void render_flags_set_extra(int arg0) {
    scene_render_flags_extra = arg0;
}
