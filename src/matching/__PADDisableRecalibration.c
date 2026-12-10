typedef unsigned char u8;
typedef unsigned int u32;

extern volatile u8 RecalibrationFlag : 0x800030E3;
extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

int __PADDisableRecalibration(int disable) {
    u32 enabled = OSDisableInterrupts();
    int previous;

    if ((RecalibrationFlag & 0x40) != 0) {
        previous = 1;
    } else {
        previous = 0;
    }

    RecalibrationFlag &= (u8)~0x40;
    if (disable != 0) {
        RecalibrationFlag |= 0x40;
    }

    OSRestoreInterrupts(enabled);
    return previous;
}
