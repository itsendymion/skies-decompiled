typedef unsigned char u8;

extern u8 texture_cache_error[];

u8 *render_texture_get_error(void) {
    return texture_cache_error;
}
