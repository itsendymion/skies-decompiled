typedef unsigned int u32;
typedef unsigned char u8;

typedef struct SIRegs {
    u8 _pad0[0x30];
    u32 polling;
} SIRegs;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

extern u32 Si_802FC734[];
extern volatile SIRegs SiRegs : 0xCC006400;

u32 fn_80265DDC(u32 mask) {
    u32 enabled;

    if (mask == 0) {
        return Si_802FC734[1];
    }

    enabled = OSDisableInterrupts();
    mask = (mask >> 24) & 0xF0;
    mask = Si_802FC734[1] & ~mask;
    SiRegs.polling = mask;
    Si_802FC734[1] = mask;
    OSRestoreInterrupts(enabled);

    return mask;
}
