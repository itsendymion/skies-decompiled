typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef enum GXTexFmt {
    GX_TF_I4 = 0x0,
    GX_TF_I8 = 0x1,
    GX_TF_IA4 = 0x2,
    GX_TF_IA8 = 0x3,
    GX_TF_RGB565 = 0x4,
    GX_TF_RGB5A3 = 0x5,
    GX_TF_RGBA8 = 0x6,
    GX_TF_CMPR = 0xE
} GXTexFmt;

typedef enum GXTexWrapMode {
    GX_CLAMP,
    GX_REPEAT,
    GX_MIRROR
} GXTexWrapMode;

typedef struct GXTexObject {
    u32 mode_0;
    u32 mode_1;
    u32 image_0;
    u32 image_3;
    void *user_data;
    GXTexFmt format;
    u32 texture_lookup_name;
    u16 load_count;
    u8 load_format;
    u8 flags;
} GXTexObject;

extern void *memset(void *destination, int value, u32 length);

void fn_8024FDD0(
    void *object,
    void *image,
    u16 width,
    u16 height,
    GXTexFmt format,
    GXTexWrapMode wrap_s,
    GXTexWrapMode wrap_t,
    u8 mipmap
) {
    u32 image_base;
    u32 maximum_level;
    u16 row_shift;
    u16 column_shift;
    u32 row_count;
    u32 column_count;
    GXTexObject *texture = (GXTexObject *)object;

    memset(texture, 0, 0x20);
    texture->mode_0 =
        (texture->mode_0 & ~3U) | wrap_s;
    texture->mode_0 =
        (texture->mode_0 & ~(3U << 2)) | (wrap_t << 2);
    texture->mode_0 =
        (texture->mode_0 & ~(1U << 4)) | (1U << 4);
    if (mipmap != 0) {
        u8 encoded_maximum;

        texture->flags |= 1;
        if ((u32)format - 8 <= 2) {
            texture->mode_0 =
                (texture->mode_0 & 0xFFFFFF1FU) | 0xA0;
        } else {
            texture->mode_0 =
                (texture->mode_0 & 0xFFFFFF1FU) | 0xC0;
        }
        if (width > height) {
            maximum_level = 31 - __cntlzw(width);
        } else {
            maximum_level = 31 - __cntlzw(height);
        }
        encoded_maximum = 16.0f * maximum_level;
        texture->mode_1 =
            (texture->mode_1 & ~(0xFFU << 8)) |
            (encoded_maximum << 8);
    } else {
        texture->mode_0 =
            (texture->mode_0 & 0xFFFFFF1FU) | 0x80;
    }
    texture->format = format;
    texture->image_0 =
        (texture->image_0 & ~0x3FFU) | (width - 1);
    texture->image_0 =
        (texture->image_0 & ~(0x3FFU << 10)) |
        ((height - 1) << 10);
    texture->image_0 =
        (texture->image_0 & ~(0xFU << 20)) |
        ((format & 0xF) << 20);
    image_base = ((u32)image >> 5) & 0x01FFFFFF;
    texture->image_3 =
        (texture->image_3 & ~0x001FFFFFU) | image_base;

    switch (format & 0xF) {
    case 0:
    case 8:
        texture->load_format = 1;
        row_shift = 3;
        column_shift = 3;
        break;
    case 1:
    case 2:
    case 9:
        texture->load_format = 2;
        row_shift = 3;
        column_shift = 2;
        break;
    case 3:
    case 4:
    case 5:
    case 10:
        texture->load_format = 2;
        row_shift = 2;
        column_shift = 2;
        break;
    case 6:
        texture->load_format = 3;
        row_shift = 2;
        column_shift = 2;
        break;
    case 14:
        texture->load_format = 0;
        row_shift = 3;
        column_shift = 3;
        break;
    default:
        texture->load_format = 2;
        row_shift = 2;
        column_shift = 2;
        break;
    }
    row_count =
        (width + (1 << row_shift) - 1) >> row_shift;
    column_count =
        (height + (1 << column_shift) - 1) >> column_shift;
    texture->load_count = (row_count * column_count) & 0x7FFF;
    texture->flags |= 2;
}
