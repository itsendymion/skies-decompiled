typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef int BOOL;

typedef void (*SICallback)(s32 chan, u32 error, void *context);

typedef struct SIControl {
    s32 chan;
    u32 poll;
    u32 inputBytes;
    void *input;
    SICallback callback;
} SIControl;

extern SIControl Si_802FC734;
extern u32 Type_802FC748[4];
extern s64 TypeTime_8031D828[4];
extern u32 cmdTypeAndStatus_80347C4C;
extern u32 __OSBusClock : 0x800000F8;
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);
extern s64 __OSGetSystemTime(void);
extern BOOL SITransfer(s32 chan, void *output, u32 outputBytes, void *input,
                       u32 inputBytes, SICallback callback, s64 delay);
extern void GetTypeCallback_802661D8(s32 chan, u32 error, void *context);

u32 SIGetType(s32 chan)
{
    BOOL enabled;
    u32 type;
    s64 diff;

    enabled = OSDisableInterrupts();
    type = Type_802FC748[chan];
    diff = __OSGetSystemTime() - TypeTime_8031D828[chan];

    if (Si_802FC734.poll & (0x80 >> chan)) {
        if (type != 8) {
            TypeTime_8031D828[chan] = __OSGetSystemTime();
            OSRestoreInterrupts(enabled);
            return type;
        } else {
            type = Type_802FC748[chan] = 0x80;
        }
    } else if (diff <= ((__OSBusClock >> 2) / 1000) * 50 && type != 8) {
        OSRestoreInterrupts(enabled);
        return type;
    } else if (diff <= ((__OSBusClock >> 2) / 1000) * 75) {
        Type_802FC748[chan] = 0x80;
    } else {
        type = Type_802FC748[chan] = 0x80;
    }

    TypeTime_8031D828[chan] = __OSGetSystemTime();
    SITransfer(chan, &cmdTypeAndStatus_80347C4C, 1, &Type_802FC748[chan], 3,
               GetTypeCallback_802661D8,
               (((__OSBusClock >> 2) / 125000) * 65) / 8);

    OSRestoreInterrupts(enabled);
    return type;
}
