typedef unsigned short u16;
typedef unsigned int u32;

typedef struct PIRegs {
    u16 pad[2];
    u16 high;
    u16 low;
} PIRegs;

extern volatile PIRegs piRegs : 0xCC005000;

u32 fn_80243E08(void) {
    return (*(volatile u16*)0xCC005004 >> 15) & 1;
}

u32 fn_80243E18(void) {
    return (piRegs.high << 16) | piRegs.low;
}
