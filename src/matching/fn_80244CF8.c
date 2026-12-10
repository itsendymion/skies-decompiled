typedef int s32;
typedef unsigned int u32;

extern s32 EXISelect(s32 channel, s32 device, s32 frequency);
extern s32 EXIImm(s32 channel, void* data, s32 length, s32 mode, void* callback);
extern s32 EXISync(s32 channel);
extern s32 EXIDeselect(s32 channel);

s32 fn_80244CF8(s32 channel, void* status) {
    u32 command;
    s32 failed;

    if (EXISelect(channel, 0, 4) == 0) {
        return -3;
    }

    command = 0x83000000;
    failed = (u32)__cntlzw((u32)EXIImm(channel, &command, 2, 1, 0)) >> 5;
    failed |= (u32)__cntlzw((u32)EXISync(channel)) >> 5;
    failed |= (u32)__cntlzw((u32)EXIImm(channel, status, 1, 0, 0)) >> 5;
    failed |= (u32)__cntlzw((u32)EXISync(channel)) >> 5;
    failed |= (u32)__cntlzw((u32)EXIDeselect(channel)) >> 5;

    if (failed != 0) {
        return -3;
    }
    return 0;
}
