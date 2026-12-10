typedef unsigned int u32;

extern u32 WorkAroundType_803479BC;
extern u32 WorkAroundSeekLocation_803479C0;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

void __DVDLowSetWAType(u32 type, u32 seek_location) {
    u32 enabled = OSDisableInterrupts();

    WorkAroundType_803479BC = type;
    WorkAroundSeekLocation_803479C0 = seek_location;

    OSRestoreInterrupts(enabled);
}
