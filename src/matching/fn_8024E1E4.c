typedef unsigned int u32;
typedef unsigned short u16;

extern volatile u16 *__peReg;

void fn_8024E1E4(u32 arg0) {
    volatile u16 *reg = __peReg + 1;

    *reg = (u16)((*reg & ~0x4u) | ((arg0 & 0xff) << 2));
}
