typedef signed int s32;
typedef unsigned int u32;

extern volatile u32 __SIRegs[64] : 0xCC006400;
extern u32 Type_802FC748[4];

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

u32 fn_80265C34(s32 channel) {
    u32 enabled;
    u32 status;

    enabled = OSDisableInterrupts();
    status = __SIRegs[14];
    status >>= (3 - channel) * 8;
    if (status & 8) {
        if (!(Type_802FC748[channel] & 0x80)) {
            Type_802FC748[channel] = 8;
        }
    }
    OSRestoreInterrupts(enabled);
    return status;
}
