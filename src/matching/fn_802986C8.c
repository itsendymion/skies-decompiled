typedef unsigned char u8;

int render_texture_copy_and_flush(void *arg0, void *arg1, void *arg2, int arg3);

int render_texture_copy_image_at_offset(u8 *arg0, void *arg1, u8 *arg2, void *arg3) {
    arg2 += *(int *)(arg0 + 0x1c);
    render_texture_copy_and_flush(arg2, arg1, arg3, 0);
    return 0;
}
