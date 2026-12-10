typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef long long s64;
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
extern s32 __EXIProbeStartTime[2] : 0x800030C0;
extern u32 __OSBusClock : 0x800000F8;
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);
extern s64 OSGetTime(void);

#define EXI_REG(chan, idx) __EXIRegs[(chan) * 5 + (idx)]

#pragma scheduling off
BOOL __EXIProbe_80263D0C(s32 chan)
{
    EXIControl *exi = &Ecb_8031D648[chan];
    BOOL enabled;
    BOOL rc;
    u32 cpr;
    u32 timerClock;
    s32 t;

    if (chan == 2) {
        return 1;
    }

    rc = 1;
    enabled = OSDisableInterrupts();
    cpr = EXI_REG(chan, 0);
    if (!(exi->state & 8)) {
        if (cpr & 0x800) {
            EXI_REG(chan, 0) = (EXI_REG(chan, 0) & 0x7F5) | 0x800;
            __EXIProbeStartTime[chan] = exi->idTime = 0;
        }
        if (cpr & 0x1000) {
            timerClock = (__OSBusClock >> 2) / 1000;
            t = (s32)((OSGetTime() / timerClock) / 100) + 1;
            if (__EXIProbeStartTime[chan] == 0) {
                __EXIProbeStartTime[chan] = t;
            }
            if (t - __EXIProbeStartTime[chan] < 3) {
                rc = 0;
            }
        } else {
            __EXIProbeStartTime[chan] = exi->idTime = 0;
            rc = 0;
        }
    } else if (!(cpr & 0x1000) || (cpr & 0x800)) {
        __EXIProbeStartTime[chan] = exi->idTime = 0;
        rc = 0;
    }

    OSRestoreInterrupts(enabled);
    return rc;
}
#pragma scheduling reset
