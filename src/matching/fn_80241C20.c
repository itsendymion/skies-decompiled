typedef unsigned char u8;
typedef unsigned int u32;

typedef struct OSContext {
    u8 data[0x2C8];
} OSContext;

typedef struct SIRegs {
    u32 status;
    u32 pad;
    u32 callback_argument;
} SIRegs;

extern void (*lbl_80347AE0)(u32 status);
extern volatile SIRegs siRegs : 0xCC006C00;

extern void OSClearContext(OSContext* context);
extern void OSSetCurrentContext(OSContext* context);

void fn_80241C20(u32 interrupt, OSContext* current_context) {
    u32 status;
    OSContext context;

    (void)interrupt;

    status = siRegs.status;
    siRegs.status = status | 8;

    OSClearContext(&context);
    OSSetCurrentContext(&context);

    if (lbl_80347AE0 != 0) {
        lbl_80347AE0(siRegs.callback_argument);
    }

    OSClearContext(&context);
    OSSetCurrentContext(current_context);
}
