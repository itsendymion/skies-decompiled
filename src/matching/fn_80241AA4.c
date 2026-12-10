typedef unsigned int u32;

u32 fn_80241AA4(void) {
    return (*(volatile u32*)0xCC006C04 >> 8) & 0xFF;
}
