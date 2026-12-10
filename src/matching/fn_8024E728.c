typedef unsigned char u8;
typedef unsigned int u32;

extern u8 *gx;

void fn_8024E728(u32 value) {
    u8 *data = gx;
    u32 reg = *(u32 *)(data + 0x204);

    reg = (reg & ~0x80000U) | ((value & 0xff) << 19);
    *(u32 *)(data + 0x204) = reg;

    *(volatile u8 *)0xCC008000 = 0x61;
    *(volatile u32 *)0xCC008000 = 0xFE080000;
    *(volatile u8 *)0xCC008000 = 0x61;
    *(volatile u32 *)0xCC008000 = *(u32 *)(data + 0x204);
}
