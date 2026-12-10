typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct OSContext {
    u8 data[0x2C0];
    u8 tail[8];
} OSContext;

typedef struct VIRegs {
    u16 pad[5];
    u16 control;
} VIRegs;

extern void (*lbl_80347B20)(void);
extern volatile VIRegs viRegs : 0xCC005000;

extern void OSClearContext(OSContext* context);
extern void OSSetCurrentContext(OSContext* context);

void fn_802421C8(u32 interrupt, OSContext* current_context) {
    u32 value;
    OSContext context;

    (void)interrupt;

    value = viRegs.control;
    viRegs.control = (u16)((value & ~0x88u) | 0x20u);

    OSClearContext(&context);
    OSSetCurrentContext(&context);

    if (lbl_80347B20 != 0) {
        lbl_80347B20();
    }

    OSClearContext(&context);
    OSSetCurrentContext(current_context);
}
