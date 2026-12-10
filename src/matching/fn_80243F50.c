typedef unsigned short u16;
typedef unsigned int u32;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

typedef struct VIRegs {
    u16 pad[5];
    u16 control;
} VIRegs;

extern volatile VIRegs viRegs : 0xCC005000;

void fn_80243F50(void) {
    u32 enabled;
    u16 value;

    enabled = OSDisableInterrupts();
    value = viRegs.control;
    viRegs.control = (value & -0xA9) | 4;
    OSRestoreInterrupts(enabled);
}
