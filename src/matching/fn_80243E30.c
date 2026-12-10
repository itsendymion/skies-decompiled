typedef unsigned short u16;
typedef unsigned int u32;

typedef struct PIRegs {
    u16 high;
    u16 low;
} PIRegs;

extern volatile PIRegs piRegs : 0xCC005000;

void fn_80243E30(u32 value) {
    piRegs.high = value >> 16;
    piRegs.low = value;
}
