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

u32 SISetXY(u32 x, u32 y) {
    u32 enabled;
    u32 polling;

    polling = x << 16;
    polling |= y << 8;
    enabled = OSDisableInterrupts();
    Si_802FC734[1] &= 0xFC0000FF;
    Si_802FC734[1] |= polling;
    polling = Si_802FC734[1];
    SiRegs.polling = polling;
    OSRestoreInterrupts(enabled);

    return polling;
}
