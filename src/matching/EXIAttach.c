typedef signed int BOOL;
typedef signed int s32;
typedef unsigned int u32;

typedef struct OSContext OSContext;
typedef void (*EXICallback)(s32 channel, OSContext* context);

typedef struct EXIControl {
    EXICallback exiCallback;
    EXICallback tcCallback;
    EXICallback extCallback;
    volatile u32 state;
    int immLen;
    unsigned char* immBuf;
    u32 dev;
    u32 id;
    s32 idTime;
    int items;
    struct {
        u32 dev;
        EXICallback callback;
    } queue[3];
} EXIControl;

extern EXIControl Ecb_8031D648[3];
extern BOOL __EXIProbe_80263D0C(s32 channel);
extern BOOL fn_80264A94(s32 channel, u32 device, u32* id);
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);
extern u32 fn_80263C48(s32 channel, BOOL exi, BOOL tc, BOOL ext);
extern u32 __OSUnmaskInterrupts(u32 mask);

inline static BOOL EXIProbeInline(s32 channel) {
    EXIControl* control = &Ecb_8031D648[channel];
    BOOL result;
    u32 id;

    result = __EXIProbe_80263D0C(channel);
    if (result != 0 && control->idTime == 0) {
        result = fn_80264A94(channel, 0, &id) ? 1 : 0;
    }
    return result;
}

inline static BOOL EXIAttachInline(s32 channel, EXICallback callback) {
    EXIControl* control = &Ecb_8031D648[channel];
    BOOL enabled;

    enabled = OSDisableInterrupts();
    if ((control->state & 8) || !__EXIProbe_80263D0C(channel)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    fn_80263C48(channel, 1, 0, 0);
    control->extCallback = callback;
    __OSUnmaskInterrupts(0x100000u >> (3 * channel));
    control->state |= 8;
    OSRestoreInterrupts(enabled);
    return 1;
}

BOOL fn_80263FB4(s32 channel, EXICallback callback) {
    EXIControl* control = &Ecb_8031D648[channel];
    BOOL enabled;
    BOOL result;

    EXIProbeInline(channel);
    enabled = OSDisableInterrupts();
    if (control->idTime == 0) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    result = EXIAttachInline(channel, callback);
    OSRestoreInterrupts(enabled);
    return result;
}
