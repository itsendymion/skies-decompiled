typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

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
extern s32 __EXIProbe_80263D0C(s32 channel);
extern s32 fn_80264A94(s32 channel, u32 device, u32 *id);

#pragma scheduling off
s32 fn_80263E80(s32 channel)
{
    EXIControl *exi = &Ecb_8031D648[channel];
    s32 result;
    u32 id;

    result = __EXIProbe_80263D0C(channel);
    if (result != 0 && exi->idTime == 0) {
        result = fn_80264A94(channel, 0, &id) ? 1 : 0;
    }

    return result;
}
#pragma scheduling reset
