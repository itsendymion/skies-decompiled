typedef unsigned int u32;

void fn_80241A5C(u32 value) {
    volatile u32* si = (volatile u32*)0xCC006C00;
    u32 reg = *++si;

    reg = __rlwimi(reg & 0xFFFFFF00, value, 0, 24, 31);
    *si = reg;
}
