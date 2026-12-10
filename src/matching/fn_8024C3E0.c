typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef double f64;

typedef struct OSContext {
    u32 gpr[32];
    u32 cr;
    u32 lr;
    u32 ctr;
    u32 xer;
    f64 fpr[32];
    u32 fpscr_pad;
    u32 fpscr;
    u32 srr0;
    u32 srr1;
    u16 mode;
    u16 state;
    u32 gqr[8];
    f64 psf[32];
} OSContext;

typedef struct GXData {
    u16 vertexCount;
    u16 bpSent;
    u16 vertexNum;
    u16 vertexLimit;
    u32 cpEnable;
    u32 cpStatus;
} GXData;

typedef void (*GXBreakPtCallback)(void);

extern volatile u16 *__cpReg;
extern GXData * const gx;
extern void *lbl_80347BA8;
extern u32 lbl_80347BB0;
extern GXBreakPtCallback lbl_80347BB4;
extern u32 lbl_80347BB8;

extern void fn_80237E70(void *thread);
extern void fn_802380F8(void *thread);
extern void fn_8024CAAC(u8 overflow, u8 underflow);
extern void fn_8024CAE8(u8 overflow, u8 underflow);
extern void OSClearContext(OSContext *context);
extern void OSSetCurrentContext(OSContext *context);

#define GET_REG_FIELD(reg, size, shift) \
    ((int)((reg) >> (shift)) & ((1 << (size)) - 1))

void fn_8024C3E0(s16 interrupt, OSContext *context)
{
    OSContext exceptionContext;

    gx->cpStatus = __cpReg[0];
    if (GET_REG_FIELD(gx->cpEnable, 1, 3) &&
        GET_REG_FIELD(gx->cpStatus, 1, 1)) {
        fn_80237E70(lbl_80347BA8);
        lbl_80347BB0 = 0;
        fn_8024CAE8(1, 1);
        fn_8024CAAC(1, 0);
    }
    if (GET_REG_FIELD(gx->cpEnable, 1, 2) &&
        GET_REG_FIELD(gx->cpStatus, 1, 0)) {
        lbl_80347BB8++;
        fn_8024CAAC(0, 1);
        fn_8024CAE8(1, 0);
        lbl_80347BB0 = 1;
        fn_802380F8(lbl_80347BA8);
    }
    if (GET_REG_FIELD(gx->cpEnable, 1, 5) &&
        GET_REG_FIELD(gx->cpStatus, 1, 4)) {
        gx->cpEnable = gx->cpEnable & 0xFFFFFFDF;
        __cpReg[1] = gx->cpEnable;
        if (lbl_80347BB4 != 0) {
            OSClearContext(&exceptionContext);
            OSSetCurrentContext(&exceptionContext);
            lbl_80347BB4();
            OSClearContext(&exceptionContext);
            OSSetCurrentContext(context);
        }
    }
}
