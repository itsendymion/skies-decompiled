typedef unsigned int u32;
typedef unsigned char u8;

typedef struct SIRegs {
    u8 _pad0[0x30];
    u32 polling;
    u32 comcsr;
    u32 status;
} SIRegs;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

extern u32 Si_802FC734[];
extern volatile SIRegs SiRegs : 0xCC006400;

u32 fn_80265D40(u32 mask) {
    u32 enabled;
    u32 clear_mask;

    if (mask == 0) {
        return Si_802FC734[1];
    }

    enabled = OSDisableInterrupts();
    mask = mask >> 24;
    clear_mask = (mask >> 4) & 0xF;
    Si_802FC734[1] &= ~clear_mask;
    mask &= clear_mask | 0x03FFFFF0;
    mask &= 0xFC0000FF;
    Si_802FC734[1] |= mask;
    mask = Si_802FC734[1];
    SiRegs.status = 0x80000000;
    SiRegs.polling = mask;
    OSRestoreInterrupts(enabled);

    return mask;
}
