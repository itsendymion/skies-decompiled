typedef unsigned int u32;
typedef unsigned short u16;

extern volatile u16 *__peReg;

void fn_8024E0E8(u32 arg0, u32 arg1) {
    __peReg[3] = (u16)((arg0 << 8) | (arg1 & 0xff));
}
