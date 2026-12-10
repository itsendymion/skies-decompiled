typedef signed int s32;
typedef unsigned int u32;

typedef struct EXIControl80263F00 {
    unsigned char pad_00[0x20];
    s32 id_time;
    unsigned char pad_24[0x1C];
} EXIControl80263F00;

extern EXIControl80263F00 Ecb_8031D648[];
extern s32 __EXIProbeStartTime[] : 0x800030C0;
extern s32 __EXIProbe_80263D0C(s32 channel);
extern s32 fn_80264A94(s32 channel, u32 device, u32 *id);

#pragma scheduling off
s32 fn_80263F00(s32 channel)
{
    EXIControl80263F00 *exi = &Ecb_8031D648[channel];
    s32 result;
    u32 id;

    result = __EXIProbe_80263D0C(channel);
    if (result != 0 && exi->id_time == 0) {
        result = fn_80264A94(channel, 0, &id) ? 1 : 0;
    }

    if (result != 0) {
        return 1;
    }
    if (__EXIProbeStartTime[channel] != 0) {
        return 0;
    }
    return -1;
}
#pragma scheduling reset
