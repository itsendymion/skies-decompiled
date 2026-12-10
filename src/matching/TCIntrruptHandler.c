typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct OSContext {
    u32 gpr[32];
    u32 control[4];
    double fpr[32];
    u32 extended[78];
} OSContext;

typedef void (*EXICallback)(s32 chan, OSContext *context);
typedef struct EXIControl {
    EXICallback exiCallback;
    EXICallback tcCallback;
    EXICallback extCallback;
    volatile u32 state;
    s32 immLen;
    u8 *immBuf;
    u32 dev;
    u32 id;
    s32 idTime;
    s32 items;
    struct { u32 dev; EXICallback callback; } queue[3];
} EXIControl;

extern EXIControl Ecb_8031D648[3];
extern volatile u32 __EXIRegs[15] : 0xCC006800;
extern u32 __OSMaskInterrupts(u32 mask);
extern void OSClearContext(OSContext *context);
extern void OSSetCurrentContext(OSContext *context);

#define EXI_REG(chan, idx) __EXIRegs[(chan) * 5 + (idx)]

/*
 * SDK EXIClearInterrupts (out of line at fn_80263C48), inlined as in retail;
 * CodeWarrior keeps stack slots for the inlined locals, which places the
 * exception context at retail's sp+0x20 (frame 0x2F8).
 */
static inline u32 EXIClearInterrupts(s32 chan, int exi, int tc, int ext)
{
    u32 cpr;
    u32 prev;

    cpr = prev = EXI_REG(chan, 0);
    prev &= 0x7F5;
    if (exi != 0) {
        prev |= 2;
    }
    if (tc != 0) {
        prev |= 8;
    }
    if (ext != 0) {
        prev |= 0x800;
    }
    EXI_REG(chan, 0) = prev;
    return cpr;
}

static inline void CompleteTransfer(s32 chan)
{
    EXIControl *exi = &Ecb_8031D648[chan];
    u8 *buf;
    u32 data;
    s32 i;
    s32 len;

    if (exi->state & 3) {
        if ((exi->state & 2) && (len = exi->immLen)) {
            buf = exi->immBuf;
            data = EXI_REG(chan, 4);
            for (i = 0; i < len; i++) {
                *buf++ = (u8)((data >> ((3 - i) * 8)) & 0xFF);
            }
        }
        exi->state &= ~3;
    }
}

#pragma scheduling off
void TCIntrruptHandler_80264480(s16 interrupt, OSContext *context)
{
    OSContext exceptionContext;
    s32 chan;
    EXIControl *exi;
    EXICallback callback;

    chan = (interrupt - 10) / 3;
    exi = &Ecb_8031D648[chan];
    __OSMaskInterrupts(0x80000000u >> interrupt);
    EXIClearInterrupts(chan, 0, 1, 0);
    callback = exi->tcCallback;
    if (callback) {
        exi->tcCallback = 0;
        CompleteTransfer(chan);

        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        callback(chan, context);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}
#pragma scheduling reset
