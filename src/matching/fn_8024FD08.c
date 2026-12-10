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

void fn_8024FD08(
    GXTexFmt format,
    u16 width,
    u16 height,
    u32 *row_tiles,
    u32 *column_tiles,
    u32 *component_tiles
) {
    u32 row_shift;
    u32 column_shift;

    get_tile_shift(format, &row_shift, &column_shift);
    if (width == 0) {
        width = 1;
    }
    if (height == 0) {
        height = 1;
    }
    *row_tiles = (width + (1 << row_shift) - 1) >> row_shift;
    *column_tiles =
        (height + (1 << column_shift) - 1) >> column_shift;
    *component_tiles =
        (format == GX_TF_RGBA8 || format == GX_TF_Z24X8) ? 2 : 1;
}
