typedef unsigned char u8;
typedef unsigned int u32;

extern u8* gx;

void fn_8024DD6C(u32 value) {
    u8* data = gx;
    u32 reg = *(u32*)(data + 0x204);
    u32 v = value & 0xFF;

    reg = (reg & ~0xFU) | v;
    *(u32*)(data + 0x204) = reg;

    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u32*)0xCC008000 = 0x103F;
    *(volatile u32*)0xCC008000 = v;

    *(u32*)(data + 0x4F4) |= 4;
}
