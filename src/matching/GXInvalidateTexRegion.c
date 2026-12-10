typedef unsigned char u8;
typedef unsigned short u16;
typedef signed long s32;
typedef unsigned long u32;

typedef struct GXTexRegion {
    u32 image1;
    u32 image2;
    u16 size_even;
    u16 size_odd;
    u8 is_32b_mipmap;
    u8 is_cached;
} GXTexRegion;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
} PPCWGPipe;

extern volatile PPCWGPipe GXWGFifo : 0xCC008000;
extern void __GXFlushTextureState(void);

#define GET_REG_FIELD(reg, size, shift) \
    ((int)((reg) >> (shift)) & ((1 << (size)) - 1))

#define SET_REG_FIELD(reg, size, shift, value)                         \
    do {                                                               \
        (reg) = ((u32)(reg) & ~(((1 << (size)) - 1) << (shift))) |    \
                ((u32)(value) << (shift));                             \
    } while (0)

#define GX_WRITE_RAS_REG(value)       \
    do {                              \
        GXWGFifo.u8 = (u8)0x61;       \
        GXWGFifo.u32 = (u32)(value);  \
    } while (0)

void fn_80250744(GXTexRegion *region)
{
    s32 even_width;
    s32 even_height;
    s32 odd_width;
    s32 odd_height;
    s32 count;
    u32 even_command;
    u32 odd_command;
    GXTexRegion *r = region;

    even_width = GET_REG_FIELD(r->image1, 3, 15) - 1;
    even_height = GET_REG_FIELD(r->image1, 3, 18) - 1;
    odd_width = GET_REG_FIELD(r->image2, 3, 15) - 1;
    odd_height = GET_REG_FIELD(r->image2, 3, 18) - 1;
    if (even_width < 0) {
        even_width = 0;
    }
    if (even_height < 0) {
        even_height = 0;
    }
    if (odd_width < 0) {
        odd_width = 0;
    }
    if (odd_height < 0) {
        odd_height = 0;
    }

    count = even_width + even_height;
    if (r->is_32b_mipmap) {
        count = odd_width + odd_height - 2 + count;
    }

    even_command = 0;
    SET_REG_FIELD(even_command, 9, 0, GET_REG_FIELD(r->image1, 9, 6));
    SET_REG_FIELD(even_command, 4, 9, count);
    SET_REG_FIELD(even_command, 8, 24, 0x66);
    if (odd_width != 0) {
        count = odd_width + odd_height;
        if (r->is_32b_mipmap) {
            count = even_width + even_height - 2 + count;
        }
        odd_command = 0;
        SET_REG_FIELD(odd_command, 9, 0, GET_REG_FIELD(r->image2, 9, 6));
        SET_REG_FIELD(odd_command, 4, 9, count);
        SET_REG_FIELD(odd_command, 8, 24, 0x66);
    }

    __GXFlushTextureState();
    GX_WRITE_RAS_REG(even_command);
    if (odd_width != 0) {
        GX_WRITE_RAS_REG(odd_command);
    }
    __GXFlushTextureState();
}
