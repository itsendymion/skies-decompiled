extern int scene_render_flags;

/*
 * Sets the global render-flag word; fld_storm1_wall_task uses it to OR in
 * 0x00405000 temporarily and then restore the saved value.
 */
void render_flags_set_word(int arg0) {
    scene_render_flags = arg0;
}
