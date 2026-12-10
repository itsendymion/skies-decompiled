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
    u32 psf_pad;
    f64 psf[32];
} OSContext;

typedef void (*PADSamplingCallback)(void);

__declspec(section ".sdata") extern PADSamplingCallback lbl_80347AD4;

void OSClearContext(OSContext *context);
void OSSetCurrentContext(OSContext *context);

void fn_80241570(int interrupt, OSContext *context)
{
    OSContext exception_context;

    if (lbl_80347AD4) {
        OSClearContext(&exception_context);
        OSSetCurrentContext(&exception_context);
        lbl_80347AD4();
        OSClearContext(&exception_context);
        OSSetCurrentContext(context);
    }
}
