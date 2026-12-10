typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

extern volatile u16 __DSPRegs[] : 0xCC005000;

BOOL OSDisableInterrupts(void);
void OSRestoreInterrupts(BOOL enabled);

void fn_80242004(u32 type, u32 main_memory_address, u32 aram_address,
                 u32 length)
{
    BOOL enabled;

    enabled = OSDisableInterrupts();

    __DSPRegs[16] =
        (u16)(__DSPRegs[16] & ~0x03FF) | (u16)(main_memory_address >> 16);
    __DSPRegs[17] =
        (u16)(__DSPRegs[17] & ~0xFFE0) | (u16)(main_memory_address & 0xFFFF);
    __DSPRegs[18] =
        (u16)(__DSPRegs[18] & ~0x03FF) | (u16)(aram_address >> 16);
    __DSPRegs[19] =
        (u16)(__DSPRegs[19] & ~0xFFE0) | (u16)(aram_address & 0xFFFF);
    __DSPRegs[20] =
        (u16)((__DSPRegs[20] & ~0x8000) | (type << 15));
    __DSPRegs[20] =
        (u16)(__DSPRegs[20] & ~0x03FF) | (u16)(length >> 16);
    __DSPRegs[21] =
        (u16)(__DSPRegs[21] & ~0xFFE0) | (u16)(length & 0xFFFF);

    OSRestoreInterrupts(enabled);
}
