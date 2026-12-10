typedef unsigned short u16;

extern volatile u16 *__cpReg;

void fn_80252D78(void) {
    __cpReg[2] = 4;
}
