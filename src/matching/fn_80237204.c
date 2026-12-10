typedef unsigned int u32;
typedef int s32;

typedef void (*EXICallback)(s32 channel, void *context);

extern void DCInvalidateRange(void *buffer, u32 length);
extern s32 EXILock(s32 channel, s32 device, EXICallback callback);
extern s32 EXISelect(s32 channel, s32 device, s32 frequency);
extern s32 EXIImm(s32 channel, void *buffer, s32 length, s32 mode,
                  EXICallback callback);
extern s32 EXISync(s32 channel);
extern s32 EXIDma(s32 channel, void *buffer, s32 length, s32 mode,
                  EXICallback callback);
extern s32 EXIDeselect(s32 channel);
extern s32 EXIUnlock(s32 channel);

s32 fn_80237204(void *buffer, s32 length, s32 offset)
{
    s32 error;
    u32 command;

    DCInvalidateRange(buffer, length);
    if (EXILock(0, 1, 0) == 0) {
        return 0;
    }
    if (EXISelect(0, 1, 3) == 0) {
        EXIUnlock(0);
        return 0;
    }

    command = offset << 6;
    error = 0;
    error |= !EXIImm(0, &command, 4, 1, 0);
    error |= !EXISync(0);
    error |= !EXIDma(0, buffer, length, 0, 0);
    error |= !EXISync(0);
    error |= !EXIDeselect(0);
    EXIUnlock(0);
    return !error;
}
