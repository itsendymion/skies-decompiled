typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct OSContext {
    u8 data[0x2C4];
} OSContext;

extern volatile u16* __peReg;
extern void (*lbl_80347BC4)(void);
extern u8 lbl_80347BC8;
extern int lbl_80347BCC;

extern void OSClearContext(OSContext* context);
extern void OSSetCurrentContext(OSContext* context);
extern void fn_80238354(void* queue);

void fn_8024E2D4(u32 interrupt, OSContext* current_context) {
    (void)interrupt;

    {
        volatile u16* pe = __peReg;
        u32 value = pe[5];

        pe[5] = (u16)((value & ~8u) | 8u);
    }

    lbl_80347BC8 = 1;

    if (lbl_80347BC4 != 0) {
        OSContext context;

        OSClearContext(&context);
        OSSetCurrentContext(&context);
        lbl_80347BC4();
        OSClearContext(&context);
        OSSetCurrentContext(current_context);
    }

    fn_80238354(&lbl_80347BCC);
}
