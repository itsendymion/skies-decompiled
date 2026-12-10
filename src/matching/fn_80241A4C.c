typedef unsigned int u32;

u32 fn_80241A4C(void) {
    return (*(volatile u32*)0xCC006C00 >> 1) & 1;
}
