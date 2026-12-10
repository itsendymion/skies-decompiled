typedef unsigned int u32;
typedef int BOOL;

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL enabled);
extern u32 fn_80235664(u32 mask, u32 interrupts);

u32 __OSUnmaskInterrupts(u32 global)
{
    BOOL enabled;
    u32 previous;
    u32 local;
    u32 mask;

    enabled = OSDisableInterrupts();
    previous = *(u32 *)0x800000C4;
    local = *(u32 *)0x800000C8;
    mask = (previous | local) & global;
    global = previous & ~global;
    *(u32 *)0x800000C4 = global;
    while (mask != 0) {
        mask = fn_80235664(mask, global | local);
    }
    OSRestoreInterrupts(enabled);
    return previous;
}
