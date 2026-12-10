typedef unsigned char u8;
typedef unsigned int u32;

extern u8 *gx;

void fn_8024FA9C(u32 value) {
    u8 *data = gx;
    u32 reg = *(u32 *)(data + 0x204);
    u8 v = value;

    reg = (reg & ~0x70U) | (v << 4);
    *(u32 *)(data + 0x204) = reg;

    *(volatile u8 *)0xCC008000 = 0x10;
    *(volatile u32 *)0xCC008000 = 0x1009;
    *(volatile u32 *)0xCC008000 = v;

    *(u32 *)(data + 0x4f4) |= 4;
}
