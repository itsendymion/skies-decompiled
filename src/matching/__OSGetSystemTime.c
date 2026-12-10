typedef signed int s32;
typedef signed long long s64;

extern s32 OSDisableInterrupts(void);
extern s64 OSGetTime(void);
extern void OSRestoreInterrupts(s32 enabled);

s64 __OSGetSystemTime(void)
{
    s32 enabled;
    s64 *timeAdjustAddr;
    s64 result;

    timeAdjustAddr = (s64 *)0x800030D8;
    enabled = OSDisableInterrupts();
    result = OSGetTime() + *timeAdjustAddr;
    OSRestoreInterrupts(enabled);
    return result;
}
