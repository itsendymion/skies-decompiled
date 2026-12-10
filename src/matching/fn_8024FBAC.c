typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef enum GXTexFmt {
    GX_TF_I4 = 0x0,
    GX_TF_I8 = 0x1,
    GX_TF_IA4 = 0x2,
    GX_TF_IA8 = 0x3,
    GX_TF_RGB565 = 0x4,
    GX_TF_RGB5A3 = 0x5,
    GX_TF_RGBA8 = 0x6,
    GX_TF_CMPR = 0xE,
    GX_CTF_R4 = 0x20,
    GX_CTF_RA4 = 0x22,
    GX_CTF_RA8 = 0x23,
    GX_TF_A8 = 0x27,
    GX_CTF_R8 = 0x28,
    GX_CTF_G8 = 0x29,
    GX_CTF_B8 = 0x2A,
    GX_CTF_RG8 = 0x2B,
    GX_CTF_GB8 = 0x2C,
    GX_TF_Z8 = 0x11,
    GX_TF_Z16 = 0x13,
    GX_TF_Z24X8 = 0x16,
    GX_CTF_Z4 = 0x30,
    GX_CTF_Z8M = 0x39,
    GX_CTF_Z8L = 0x3A,
    GX_CTF_Z16L = 0x3C
} GXTexFmt;

static inline void get_tile_shift(
    GXTexFmt format,
    u32 *row_shift,
    u32 *column_shift
) {
    switch (format) {
    case GX_TF_I4:
    case 0x8:
    case GX_TF_CMPR:
    case GX_CTF_R4:
    case GX_CTF_Z4:
        *row_shift = 3;
        *column_shift = 3;
        break;
    case GX_TF_I8:
    case GX_TF_IA4:
    case 0x9:
    case GX_TF_Z8:
    case GX_CTF_RA4:
    case GX_TF_A8:
    case GX_CTF_R8:
    case GX_CTF_G8:
    case GX_CTF_B8:
    case GX_CTF_Z8M:
    case GX_CTF_Z8L:
        *row_shift = 3;
        *column_shift = 2;
        break;
    case GX_TF_IA8:
    case GX_TF_RGB565:
    case GX_TF_RGB5A3:
    case GX_TF_RGBA8:
    case 0xA:
    case GX_TF_Z16:
    case GX_TF_Z24X8:
    case GX_CTF_RA8:
    case GX_CTF_RG8:
    case GX_CTF_GB8:
    case GX_CTF_Z16L:
        *row_shift = 2;
        *column_shift = 2;
        break;
    default:
        *row_shift = *column_shift = 0;
        break;
    }
}

u32 fn_8024FBAC(
    u16 width,
    u16 height,
    u32 format,
    u8 mipmap,
    u8 max_lod
) {
    u32 tile_shift_x;
    u32 tile_shift_y;
    u32 tile_bytes;
    u32 buffer_size;
    u32 horizontal_tiles;
    u32 vertical_tiles;
    u32 level;

    get_tile_shift((GXTexFmt)format, &tile_shift_x, &tile_shift_y);
    if (format == GX_TF_RGBA8 || format == GX_TF_Z24X8) {
        tile_bytes = 64;
    } else {
        tile_bytes = 32;
    }
    if (mipmap == 1) {
        buffer_size = 0;
        for (level = 0; level < max_lod; level++) {
            horizontal_tiles =
                (width + (1 << tile_shift_x) - 1) >> tile_shift_x;
            vertical_tiles =
                (height + (1 << tile_shift_y) - 1) >> tile_shift_y;
            buffer_size +=
                tile_bytes * (horizontal_tiles * vertical_tiles);
            if (width == 1 && height == 1) {
                break;
            }
            width = (width > 1) ? width >> 1 : 1;
            height = (height > 1) ? height >> 1 : 1;
        }
    } else {
        horizontal_tiles =
            (width + (1 << tile_shift_x) - 1) >> tile_shift_x;
        vertical_tiles =
            (height + (1 << tile_shift_y) - 1) >> tile_shift_y;
        buffer_size =
            horizontal_tiles * vertical_tiles * tile_bytes;
    }
    return buffer_size;
}
