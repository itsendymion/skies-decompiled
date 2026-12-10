typedef unsigned int u32;
typedef int s32;

typedef void (*EXICallback)(s32 channel, void *context);

extern void fn_80236B40(s32 channel, void *context);
extern s32 EXILock(s32 channel, s32 device, EXICallback callback);
extern s32 EXISelect(s32 channel, s32 device, s32 frequency);
extern void EXIUnlock(s32 channel);
extern s32 EXIImm(s32 channel, void *buffer, s32 length, s32 type,
                  void (*callback)(void));
extern s32 EXISync(s32 channel);
extern s32 fn_80263884(s32 channel, void *buffer, s32 length, s32 type);
extern s32 EXIDeselect(s32 channel);

s32 fn_80236BA0(void *buffer, u32 offset, u32 size)
{
    s32 err;
    u32 cmd;

    if (!EXILock(0, 1, fn_80236B40)) {
        return 0;
    }
    if (!EXISelect(0, 1, 3)) {
        EXIUnlock(0);
        return 0;
    }
    offset <<= 6;
    cmd = ((offset + 0x100) | 0xA0000000);
    err = 0;
    err |= !EXIImm(0, &cmd, 4, 1, 0);
    err |= !EXISync(0);
    err |= !fn_80263884(0, buffer, size, 1);
    err |= !EXIDeselect(0);
    EXIUnlock(0);
    return !err;
}
