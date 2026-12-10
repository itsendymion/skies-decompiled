extern void render_texture_release_all_slots(void);

void render_texture_reset_cache(void) {
    render_texture_release_all_slots();
}
