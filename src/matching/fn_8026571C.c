typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef int BOOL;

typedef struct SIBss8026571C {
    u8 pad[0x1E0];
    volatile u32 inputBufferVcount[4];
} SIBss8026571C;

extern SIBss8026571C Packet_8031D708;
extern volatile u32 __SIRegs[64] : 0xCC006400;
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);

BOOL fn_8026571C(BOOL enable)
{
    BOOL enabled;
    BOOL rc;
    u32 reg;
    s32 i;
    SIBss8026571C *storage = &Packet_8031D708;

    enabled = OSDisableInterrupts();
    reg = __SIRegs[13];
    rc = (reg & 0x08000000) ? 1 : 0;
    if (enable) {
        reg |= 0x08000000;
        for (i = 0; i < 4; ++i) {
            storage->inputBufferVcount[i] = 0;
        }
    } else {
        reg &= ~0x08000000;
    }
    reg &= ~0x80000001;
    __SIRegs[13] = reg;
    OSRestoreInterrupts(enabled);
    return rc;
}
