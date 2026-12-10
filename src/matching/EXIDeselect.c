typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef int BOOL;

typedef void (*EXICallback)(s32 chan, void *context);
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
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);
extern BOOL __EXIProbe_80263D0C(s32 chan);
extern u32 __OSUnmaskInterrupts(u32 mask);

#define EXI_REG(chan, idx) __EXIRegs[(chan) * 5 + (idx)]

#pragma scheduling off
BOOL EXIDeselect(s32 chan)
{
    EXIControl *exi = &Ecb_8031D648[chan];
    u32 cpr;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    if (!(exi->state & 4)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    exi->state &= ~4;
    cpr = EXI_REG(chan, 0);
    EXI_REG(chan, 0) = cpr & 0x405;

    if (exi->state & 8) {
        switch (chan) {
        case 0:
            __OSUnmaskInterrupts(0x100000);
            break;
        case 1:
            __OSUnmaskInterrupts(0x20000);
            break;
        }
    }

    OSRestoreInterrupts(enabled);

    if (chan != 2 && (cpr & (1u << 7))) {
        return __EXIProbe_80263D0C(chan) ? 1 : 0;
    }
    return 1;
}
#pragma scheduling reset
