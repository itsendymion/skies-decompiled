typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct OSContext {
    u8 data[0x2C8];
} OSContext;

extern volatile u16* __peReg;
extern void (*lbl_80347BC0)(u16 token);

extern void OSClearContext(OSContext* context);
extern void OSSetCurrentContext(OSContext* context);

void fn_8024E24C(u32 interrupt, OSContext* current_context) {
    OSContext context;
    u16 token = __peReg[7];

    (void)interrupt;

    if (lbl_80347BC0 != 0) {
        OSClearContext(&context);
        OSSetCurrentContext(&context);
        lbl_80347BC0(token);
        OSClearContext(&context);
        OSSetCurrentContext(current_context);
    }

    {
        volatile u16* reg = __peReg + 5;
        u32 value = *reg;

        *reg = (u16)((value & ~4u) | 4u);
    }
}
