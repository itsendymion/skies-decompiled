typedef unsigned short u16;
typedef unsigned int u32;

typedef struct VIRegs {
    u16 pad[5];
    u16 control;
} VIRegs;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

extern u32 lbl_80347B68;
extern volatile VIRegs viRegs : 0xCC005000;

void fn_80243F08(void) {
    u32 enabled;
    u32 value;

    enabled = OSDisableInterrupts();
    value = viRegs.control;
    viRegs.control = (value & -0xA9) | 0x801;
    lbl_80347B68 = 0;
    OSRestoreInterrupts(enabled);
}
