extern void block_copy_bytes(void *arg0, void *arg1, void *arg2, int arg3);
extern void DCFlushRange(void *addr, void *length);

int render_texture_copy_and_flush(void *arg0, void *arg1, void *arg2, int arg3) {
    block_copy_bytes(arg0, arg1, arg2, arg3);
    DCFlushRange(arg0, arg2);
    return 0;
}
