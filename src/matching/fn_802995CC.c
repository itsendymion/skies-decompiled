typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct RenderTextureReplaceMipLevelState {
    void *source;
    u32 field04;
    u32 field08;
    s32 width;
    s32 height;
    u32 field14;
    u32 field18;
    unsigned char *destination;
} RenderTextureReplaceMipLevelState;

extern s32 fn_8024FBAC(u16 width, u16 height, void *source, s32 one, u8 level);
extern void block_copy_bytes(void *destination, const void *source, u32 size);
extern void DCFlushRange(void *address, u32 size);

s32 render_texture_replace_mip_level(RenderTextureReplaceMipLevelState *state, const void *source, s32 divisor) {
    s32 width;
    s32 height;
    void *base_source;
    s32 level;
    s32 start;
    s32 end;

    width = state->width;
    height = state->height;
    level = width / divisor;
    base_source = state->source;
    switch (level) {
    case 1: level = 0; break;
    case 2: level = 1; break;
    case 4: level = 2; break;
    case 8: level = 3; break;
    case 16: level = 4; break;
    case 32: level = 5; break;
    case 64: level = 6; break;
    case 128: level = 7; break;
    case 256: level = 8; break;
    case 512: level = 9; break;
    case 1024: level = 10; break;
    }

    start = fn_8024FBAC((u16)width, (u16)height, base_source, 1, (u8)level);
    end = fn_8024FBAC((u16)width, (u16)height, base_source, 1,
                      (u8)(level + 1));
    width = end - start;
    block_copy_bytes(state->destination + start, source, (u32)width);
    DCFlushRange(state->destination + start, (u32)width);
    return 0;
}
