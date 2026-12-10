typedef unsigned short u16;

extern volatile u16 *__peReg;

u16 fn_8024E014(void) {
    return __peReg[7];
}
