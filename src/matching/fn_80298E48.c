typedef int s32;

extern s32 texture_cache_error[];

void render_texture_clear_error(void) {
    texture_cache_error[0] = -1;
    texture_cache_error[1] = -1;
    texture_cache_error[2] = 0;
    texture_cache_error[3] = 0;
    texture_cache_error[4] = 0;
}
