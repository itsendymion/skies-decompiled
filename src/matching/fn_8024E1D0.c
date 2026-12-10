typedef unsigned int u32;
typedef unsigned short u16;

extern volatile u16 *__peReg;

void fn_8024E1D0(u32 arg0, u32 arg1) {
    u32 value = (arg0 & 0xff) << 8;
    value = __rlwimi(value, arg1, 0, 24, 31);
    __peReg[2] = (u16)value;
}
