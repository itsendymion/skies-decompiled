typedef unsigned short u16;
typedef unsigned int u32;

typedef struct VIRegs {
    u16 pad_00[0x18];
    u16 reg30;
    u16 reg32;
    u16 pad_34;
    u16 reg36;
} VIRegs;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

extern volatile VIRegs viRegs : 0xCC005000;

void fn_802416E4(u32 arg0, u32 arg1) {
    u32 enabled;

    enabled = OSDisableInterrupts();

    viRegs.reg30 = (viRegs.reg30 & -0x400) | (arg0 >> 16);
    viRegs.reg32 = (viRegs.reg32 & -0xFFE1) | (arg0 & 0xFFFF);
    viRegs.reg36 = (viRegs.reg36 & -0x8000) | ((arg1 >> 5) & 0xFFFF);

    OSRestoreInterrupts(enabled);
}
