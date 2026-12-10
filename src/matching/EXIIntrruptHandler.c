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

typedef void (*EXICallback)(s32 channel, OSContext* context);
typedef struct EXIControl {
    EXICallback exiCallback;
    EXICallback tcCallback;
    EXICallback extCallback;
    volatile u32 state;
    s32 immLen;
    u8* immBuf;
    u32 device;
    u32 id;
    s32 idTime;
    s32 items;
    struct {
        u32 device;
        EXICallback callback;
    } queue[3];
} EXIControl;

extern EXIControl Ecb_8031D648[3];
extern volatile u32 __EXIRegs[15] : 0xCC006800;
extern void OSClearContext(OSContext* context);
extern void OSSetCurrentContext(OSContext* context);

#define EXI_REG(channel, index) __EXIRegs[(channel) * 5 + (index)]

/*
 * SDK EXIClearInterrupts (out of line at fn_80263C48), inlined as in retail;
 * CodeWarrior keeps stack slots for the inlined locals, which places the
 * block-scope exception context at retail's sp+0x18 (frame 0x2F8).
 */
static inline u32 EXIClearInterrupts(s32 channel, int exi, int tc, int ext)
{
    u32 cpr;
    u32 prev;

    cpr = prev = EXI_REG(channel, 0);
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
    EXI_REG(channel, 0) = prev;
    return cpr;
}

#pragma scheduling off
void EXIIntrruptHandler_802643B8(s16 interrupt, OSContext* context)
{
    s32 channel;
    EXIControl* control;
    EXICallback callback;

    channel = (interrupt - 9) / 3;
    control = &Ecb_8031D648[channel];
    EXIClearInterrupts(channel, 1, 0, 0);
    callback = control->exiCallback;
    if (callback != 0) {
        OSContext exceptionContext;

        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        callback(channel, context);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}
#pragma scheduling reset
