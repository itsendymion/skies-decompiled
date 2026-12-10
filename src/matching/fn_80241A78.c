typedef unsigned int u32;

u32 fn_80241A78(void) {
    return *(volatile u32*)0xCC006C04 & 0xFF;
}

void fn_80241A88(u32 value) {
    volatile u32* si = (volatile u32*)0xCC006C00;
    u32 reg = *++si;

    reg = __rlwimi(reg & 0xFFFF00FF, value, 8, 16, 23);
    *si = reg;
}
