typedef struct {
    unsigned char pad_0[0x14];
    void *field_14;
    unsigned char pad_18[0x4];
    void *field_1C;
} RenderTextureCopyOutUnk;

extern void block_copy_bytes(void *dst, void *src, void *size);
extern void DCFlushRange(void *addr, void *length);

int render_texture_copy_out(void *arg0, RenderTextureCopyOutUnk *arg1) {
    RenderTextureCopyOutUnk *obj = arg1;

    block_copy_bytes(arg0, obj->field_1C, obj->field_14);
    DCFlushRange(arg0, obj->field_14);
    return 0;
}
