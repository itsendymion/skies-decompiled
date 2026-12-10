typedef unsigned short u16;

typedef struct VIRegs {
    u16 pad_00[0x18];
    u16 reg30;
    u16 reg32;
    u16 pad_34;
    u16 reg36;
} VIRegs;

extern volatile VIRegs viRegs : 0xCC005000;

void fn_8024176C(void) {
    viRegs.reg36 |= 0x8000;
}

void fn_80241784(void) {
    viRegs.reg36 &= ~0x8000;
}
