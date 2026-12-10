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
    struct {
        u32 dev;
        EXICallback callback;
    } queue[3];
} EXIControl;

extern EXIControl Ecb_8031D648[3];
extern volatile u32 __EXIRegs[15] : 0xCC006800;
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);
extern void fn_80263C48(s32 chan, BOOL exi, BOOL tc, BOOL ext);
extern u32 __OSUnmaskInterrupts(u32 mask);

#define EXI_REG(chan, idx) __EXIRegs[(chan) * 5 + (idx)]

#pragma scheduling off
BOOL EXIDma(s32 chan, void *buf, s32 len, u32 type, EXICallback callback)
{
    EXIControl *exi = &Ecb_8031D648[chan];
    BOOL enabled;

    enabled = OSDisableInterrupts();
    if ((exi->state & 3) || !(exi->state & 4)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    exi->tcCallback = callback;
    if (exi->tcCallback) {
        fn_80263C48(chan, 0, 1, 0);
        __OSUnmaskInterrupts(0x200000u >> (3 * (u32)chan));
    }

    exi->state |= 1;
    EXI_REG(chan, 1) = (u32)buf & 0x03FFFFE0;
    EXI_REG(chan, 2) = (u32)len;
    EXI_REG(chan, 3) = (type << 2) | 3;

    OSRestoreInterrupts(enabled);
    return 1;
}
#pragma scheduling reset
