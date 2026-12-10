typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GXData {
    u8 pad_000[0x1E0];
    u32 copy_display_source;
    u32 copy_display_size;
} GXData;

extern GXData * const gx;

#define SET_REG_FIELD(reg, size, shift, value) \
    do { \
        (reg) = ((u32)(reg) & ~(((1 << (size)) - 1) << (shift))) | \
                ((u32)(value) << (shift)); \
    } while (0)

void fn_8024E8A8(u16 left, u16 top, u16 width, u16 height)
{
    gx->copy_display_source = 0;
    SET_REG_FIELD(gx->copy_display_source, 10, 0, left);
    SET_REG_FIELD(gx->copy_display_source, 10, 10, top);
    SET_REG_FIELD(gx->copy_display_source, 8, 24, 0x49);

    gx->copy_display_size = 0;
    SET_REG_FIELD(gx->copy_display_size, 10, 0, width - 1);
    SET_REG_FIELD(gx->copy_display_size, 10, 10, height - 1);
    SET_REG_FIELD(gx->copy_display_size, 8, 24, 0x4A);
}
