typedef unsigned int u32;

u32 fn_80241874(void) {
    return *(volatile u32*)0xCC006C00 & 1;
}
