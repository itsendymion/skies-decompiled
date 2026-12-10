typedef unsigned int u32;
typedef unsigned short u16;

extern volatile u16 *__peReg;

void fn_8024E0FC(u32 arg0) {
    __peReg[4] = (u16)((arg0 & ~4u) | 4);
}
