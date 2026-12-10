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
extern u32 __OSMaskInterrupts(u32 mask);
extern void OSClearContext(OSContext* context);
extern void OSSetCurrentContext(OSContext* context);

#pragma scheduling off
void EXTIntrruptHandler_80264698(s16 interrupt, OSContext* context)
{
    OSContext exceptionContext;
    s32 channel;
    EXIControl* control;
    EXICallback callback;

    channel = (interrupt - 11) / 3;
    __OSMaskInterrupts(0x500000u >> (channel * 3));
    control = &Ecb_8031D648[channel];
    callback = control->extCallback;
    control->state &= ~8;
    if (callback != 0) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        control->extCallback = 0;
        callback(channel, context);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}
#pragma scheduling reset
