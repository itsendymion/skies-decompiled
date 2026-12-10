typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef int BOOL;

typedef void (*EXICallback)(s32 channel, void *context);

typedef struct EXIControl {
    EXICallback exiCallback;
    EXICallback transferCallback;
    EXICallback externalCallback;
    volatile u32 state;
    s32 immediateLength;
    u8 *immediateBuffer;
    u32 device;
    u32 id;
    s32 idTime;
    s32 itemCount;
    struct {
        u32 device;
        EXICallback callback;
    } queue[3];
} EXIControl;

extern EXIControl Ecb_8031D648[3];
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);
extern void fn_80263534(s32 channel, EXIControl *exi);

#pragma scheduling off
EXICallback fn_80263C90(s32 channel, EXICallback callback)
{
    EXIControl *exi = &Ecb_8031D648[channel];
    EXICallback previous;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    previous = exi->exiCallback;
    exi->exiCallback = callback;
    if (channel != 2) {
        fn_80263534(channel, exi);
    } else {
        fn_80263534(0, &Ecb_8031D648[0]);
    }
    OSRestoreInterrupts(enabled);
    return previous;
}
#pragma scheduling reset
