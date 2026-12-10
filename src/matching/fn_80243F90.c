typedef unsigned short u16;
typedef unsigned int u32;

u32 fn_80243F90(void) {
    return *(volatile u16*)0xCC00500A & 0x0200;
}
