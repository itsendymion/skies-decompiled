typedef unsigned char u8;
typedef unsigned int u32;

extern u8 *gx;

void fn_80251778(u32 value) {
    u8 *data = gx;
    u32 bits = ((value & 0xffU) - 1U) << 10;

    *(u32 *)(data + 0x204) = (*(u32 *)(data + 0x204) & ~0x3c00U) | bits;
    *(u32 *)(data + 0x4f4) |= 0x4U;
}
