typedef unsigned char u8;
typedef unsigned int u32;

extern u8 *gx;

void fn_80250F4C(u32 value) {
    u8 *data = gx;
    u32 bits = (value & 0xffU) << 16;

    *(u32 *)(data + 0x204) = (*(u32 *)(data + 0x204) & ~0x70000U) | bits;
    *(u32 *)(data + 0x4f4) |= 0x6U;
}
