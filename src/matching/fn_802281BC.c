extern void render_texture_release_all_slots(void);

void texture_cache_reset(int unused) {
    (void)unused;
    render_texture_release_all_slots();
}
