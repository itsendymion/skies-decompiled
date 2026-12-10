typedef unsigned char u8;

int render_texture_copy_and_flush(void *arg0, void *arg1, void *arg2, int arg3);

int render_texture_copy_whole_image(u8 *arg0, void *arg1) {
    render_texture_copy_and_flush(*(void **)(arg0 + 0x1c), arg1, *(void **)(arg0 + 0x14), 0);
    return 0;
}
