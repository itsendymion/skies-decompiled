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
extern u32 __OSMaskInterrupts(u32 mask);

#pragma scheduling off
BOOL fn_802640C0(s32 channel)
{
    EXIControl *exi = &Ecb_8031D648[channel];
    BOOL enabled;

    enabled = OSDisableInterrupts();
    if (!(exi->state & 8)) {
        OSRestoreInterrupts(enabled);
        return 1;
    }
    if ((exi->state & 0x10) && exi->device == 0) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    exi->state &= ~8;
    __OSMaskInterrupts(0x500000u >> (3 * channel));
    OSRestoreInterrupts(enabled);
    return 1;
}
#pragma scheduling reset
