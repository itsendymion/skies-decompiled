typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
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

extern char OSDumpStrings_802F98B0[] : 0x802F98B0;
extern OSContext *CurrentContext_800000D4 : 0x800000D4;
extern OSContext *CurrentFPUContext_800000D8 : 0x800000D8;

extern void OSReport(const char *format, ...);
extern s32 OSDisableInterrupts(void);
extern void OSSetCurrentContext(OSContext *context);
extern void OSRestoreInterrupts(s32 enabled);

static inline OSContext *GetCurrentContext(void)
{
    return CurrentContext_800000D4;
}

static inline void ClearContext(OSContext *context)
{
    context->mode = 0;
    context->state = 0;
    if (context == CurrentFPUContext_800000D8) {
        CurrentFPUContext_800000D8 = 0;
    }
}

void OSDumpContext(OSContext *context)
{
    u32 i;
    u32 *p;
    char *strings = OSDumpStrings_802F98B0;

    OSReport(strings, context);

    for (i = 0; i < 16; ++i) {
        OSReport(strings + 0x44, i, context->gpr[i], context->gpr[i], i + 16,
                 context->gpr[i + 16], context->gpr[i + 16]);
    }

    OSReport(strings + 0x74, context->lr, context->cr);
    OSReport(strings + 0xA4, context->srr0, context->srr1);

    OSReport(strings + 0xD4);
    for (i = 0; i < 4; ++i) {
        OSReport(strings + 0xE8, i, context->gqr[i], i + 4,
                 context->gqr[i + 4]);
    }

    if ((u32)(context->state & 1) != 0) {
        OSContext *currentContext;
        OSContext fpuContext;
        s32 enabled;

        enabled = OSDisableInterrupts();
        currentContext = GetCurrentContext();
        ClearContext(&fpuContext);
        OSSetCurrentContext(&fpuContext);

        OSReport(strings + 0x10C);
        for (i = 0; i < 32; i += 2) {
            OSReport(strings + 0x120, i, (u32)context->fpr[i], i + 1,
                     (u32)context->fpr[i + 1]);
        }
        OSReport(strings + 0x13C);
        for (i = 0; i < 32; i += 2) {
            OSReport(strings + 0x150, i, (u32)context->psf[i], i + 1,
                     (u32)context->psf[i + 1]);
        }

        ClearContext(&fpuContext);
        OSSetCurrentContext(currentContext);
        OSRestoreInterrupts(enabled);
    }

    OSReport(strings + 0x170);
    for (i = 0, p = (u32 *)context->gpr[1];
         p && (u32)p != 0xFFFFFFFF && i++ < 16; p = (u32 *)*p) {
        OSReport(strings + 0x198, p, p[0], p[1]);
    }
}
