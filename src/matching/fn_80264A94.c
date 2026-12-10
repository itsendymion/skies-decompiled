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
extern s32 __EXIProbeStartTime[2] : 0x800030C0;
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);
extern BOOL __EXIProbe_80263D0C(s32 channel);
extern void fn_80263C48(s32 channel, BOOL exi, BOOL transfer, BOOL external);
extern u32 __OSUnmaskInterrupts(u32 mask);
extern u32 __OSMaskInterrupts(u32 mask);
extern BOOL EXILock(s32 channel, u32 device, EXICallback callback);
extern BOOL EXISelect(s32 channel, u32 device, u32 frequency);
extern BOOL EXIImm(s32 channel, void *buffer, s32 length, u32 type,
                   EXICallback callback);
extern BOOL EXISync(s32 channel);
extern BOOL EXIDeselect(s32 channel);
extern void fn_80263534(s32 channel, EXIControl *exi);
extern void *fn_8025C768(void *destination, const void *source, u32 length);
extern void fn_80264A6C(s32 channel, void *context);

static inline BOOL AttachForIdRead(s32 channel, EXICallback externalCallback)
{
    EXIControl *exi = &Ecb_8031D648[channel];
    BOOL enabled;

    enabled = OSDisableInterrupts();
    if ((exi->state & 8) || !__EXIProbe_80263D0C(channel)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    fn_80263C48(channel, 1, 0, 0);
    exi->externalCallback = externalCallback;
    __OSUnmaskInterrupts(0x100000u >> (3 * channel));
    exi->state |= 8;
    OSRestoreInterrupts(enabled);
    return 1;
}

static inline BOOL UnlockAfterIdRead(s32 channel)
{
    EXIControl *exi = &Ecb_8031D648[channel];
    BOOL enabled;
    EXICallback unlockedCallback;

    enabled = OSDisableInterrupts();
    if (!(exi->state & 0x10)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    exi->state &= ~0x10;
    fn_80263534(channel, exi);
    if (0 < exi->itemCount) {
        unlockedCallback = exi->queue[0].callback;
        if (0 < --exi->itemCount) {
            fn_8025C768(&exi->queue[0], &exi->queue[1],
                        sizeof(exi->queue[0]) * exi->itemCount);
        }
        unlockedCallback(channel, 0);
    }
    OSRestoreInterrupts(enabled);
    return 1;
}

static inline BOOL DetachAfterIdRead(s32 channel)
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

#pragma scheduling off
s32 fn_80264A94(s32 channel, u32 device, u32 *id)
{
    EXIControl *exi = &Ecb_8031D648[channel];
    BOOL error;
    u32 command;
    s32 startTime;
    BOOL enabled;

    if (channel < 2 && device == 0) {
        if (!__EXIProbe_80263D0C(channel)) {
            return 0;
        }
        if (exi->idTime == __EXIProbeStartTime[channel]) {
            *id = exi->id;
            return exi->idTime;
        }
        if (!AttachForIdRead(channel, 0)) {
            return 0;
        }
        startTime = __EXIProbeStartTime[channel];
    }

    error = !EXILock(channel, device,
                     (channel < 2 && device == 0) ? fn_80264A6C : 0);
    if (!error) {
        error = !EXISelect(channel, device, 0);
        if (!error) {
            command = 0;
            error |= !EXIImm(channel, &command, 2, 1, 0);
            error |= !EXISync(channel);
            error |= !EXIImm(channel, id, 4, 0, 0);
            error |= !EXISync(channel);
            error |= !EXIDeselect(channel);
        }
        UnlockAfterIdRead(channel);
    }

    if (channel < 2 && device == 0) {
        DetachAfterIdRead(channel);
        enabled = OSDisableInterrupts();
        error |= (startTime != __EXIProbeStartTime[channel]);
        if (!error) {
            exi->id = *id;
            exi->idTime = startTime;
        }
        OSRestoreInterrupts(enabled);
        return error ? 0 : exi->idTime;
    }
    return error ? 0 : 1;
}
#pragma scheduling reset
