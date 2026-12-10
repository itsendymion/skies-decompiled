typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;

extern volatile u16 *__peReg;

void fn_8024E200(u32 arg0, u32 arg1, u32 arg2) {
    u8 value = arg0;
    volatile u16 *reg = __peReg;
    u32 clean = value & ~0xeu;
    u32 combined = clean | (arg1 << 1);
    u32 masked = combined & ~0x10u;
    u32 shifted = (arg2 & 0xffu) << 4;

    *reg = (u16)(masked | shifted);
}
