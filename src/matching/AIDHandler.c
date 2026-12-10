typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

typedef struct OSContext {
    u8 data[0x2C8];
} OSContext;

typedef void (*AIDCallback)(void);

extern volatile u16 __DSPRegs[] : 0xCC005000;
extern AIDCallback lbl_80347AE4;
extern u8 *lbl_80347AE8;
extern volatile s32 lbl_80347AF4;

void OSClearContext(OSContext *context);
void OSSetCurrentContext(OSContext *context);
void fn_80241D48(AIDCallback callback);

void fn_80241C9C(s16 interrupt, OSContext *current_context)
{
    OSContext context;
    u16 status;

    (void)interrupt;

    status = __DSPRegs[5];
    __DSPRegs[5] = (status & ~0xA0) | 8;

    OSClearContext(&context);
    OSSetCurrentContext(&context);

    if (lbl_80347AE4 && !lbl_80347AF4) {
        lbl_80347AF4 = 1;
        if (lbl_80347AE8) {
            fn_80241D48(lbl_80347AE4);
        } else {
            lbl_80347AE4();
        }
        lbl_80347AF4 = 0;
    }

    OSClearContext(&context);
    OSSetCurrentContext(current_context);
}
