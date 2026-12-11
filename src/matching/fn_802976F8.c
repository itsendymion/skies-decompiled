typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct RenderTextureFormatAndSizeState {
    u32 type;
    u32 field_04;
    u32 field_08;
    u32 width;
    u32 height;
    u32 offset;
    u32 field_18;
} RenderTextureFormatAndSizeState;

extern u32 fn_8024FBAC(u16 width, u16 height, u32 format, u32 mipmap, u32 max_lod);

s32 render_texture_format_and_size(RenderTextureFormatAndSizeState *state, u32 width, u32 height, u32 flags) {
    u32 zero = 0;
    u32 format = 0;
    u32 packed;
    u32 level;
    u32 result;
    s32 bias;

    state->type = flags & 0xFF;
    state->width = width;
    state->height = height;
    state->field_08 = state->field_18 = zero;

    if (flags & 0x100) {
        format |= 0x80000000;
    }
    if (flags & 0x200) {
        format |= 0x8000;
    }
    if (flags & 0x400) {
        format |= 0x1000000;
    }
    if (flags & 0x800) {
        format |= (u32)0x4000 << 16;
        if (flags & 0x1000) {
            state->field_08 = 1;
        }
        if (flags & 0x2000) {
            state->field_08 = 2;
        }
    }
    state->field_18 = format;

    bias = 0;
    packed = state->field_18;
    level = packed >> 31;
    if (packed & 0x40000000) {
        switch (state->type) {
        case 8:
            bias = 0x20;
            break;
        case 9:
            bias = 0x200;
            break;
        }
    }

    result = fn_8024FBAC((u16)state->width, (u16)state->height,
                         state->type, level, 100);
    state->offset = result + bias;
    return 0;
}
