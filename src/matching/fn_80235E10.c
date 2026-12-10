typedef unsigned int u32;
typedef unsigned short u16;

extern void __OSMaskInterrupts(u32 mask);

int fn_80235E10(int enable) {
    if (enable != 0) {
        volatile u16* reg = (volatile u16*)0xCC000000;
        reg[0x2008] = 0xFF;
        __OSMaskInterrupts(0xF0000000);
    }

    return 1;
}
