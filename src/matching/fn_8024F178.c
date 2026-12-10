typedef unsigned char u8;
typedef unsigned int u32;

extern u8 *gx;

void fn_8024F178(u32 value) {
    u32 *reg = (u32 *)(gx + 0x1ec);
    u32 bits = value << 7;
    u32 current = *reg & ~0x180U;

    *reg = current | bits;
}
