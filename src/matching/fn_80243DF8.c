typedef unsigned short u16;
typedef unsigned int u32;

u32 fn_80243DF8(void) {
    return (*(volatile u16*)0xCC005000 >> 15) & 1;
}
