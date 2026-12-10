typedef signed short s16;
typedef unsigned int u32;

typedef struct OSContext OSContext;
typedef void (*DBCallback)(u32 interrupt, OSContext* context);

extern DBCallback lbl_80347C24;
volatile u32 __PIRegs[12] : 0xCC003000;

void fn_80262F10(s16 interrupt, OSContext* context) {
    __PIRegs[0] = 0x1000;
    if (lbl_80347C24 != 0) {
        lbl_80347C24(interrupt, context);
    }
}
