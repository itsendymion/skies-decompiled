typedef unsigned int u32;

extern u32 Reschedule_80347988;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

u32 OSDisableScheduler(void) {
    u32 enabled = OSDisableInterrupts();
    u32 reschedule = Reschedule_80347988;

    Reschedule_80347988 = reschedule + 1;
    OSRestoreInterrupts(enabled);

    return reschedule;
}
