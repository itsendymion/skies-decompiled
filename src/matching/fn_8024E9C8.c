typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 *gx;

void fn_8024E9C8(u16 width, u16 height) {
    u8 *data = gx;
    u32 *display_stride;
    u16 stride = width * 2;

    *(u32 *)(data + 0x1E8) = 0;
    display_stride = (u32 *)(data + 0x1E8);
    *display_stride = (*display_stride & ~0x3FFU) | (stride >> 5);
    *display_stride = (*display_stride & 0x00FFFFFFU) | 0x4D000000U;
}
