typedef unsigned int u32;
typedef long long s64;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

s64 fn_80238588(s64 time) {
    s64 *time_adjust;
    u32 enabled;
    s64 system_time;

    time_adjust = (s64 *)0x800030D8;
    enabled = OSDisableInterrupts();
    system_time = *time_adjust + time;
    OSRestoreInterrupts(enabled);
    return system_time;
}
