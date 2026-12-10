typedef unsigned int u32;
typedef signed long long s64;

extern volatile u32 __DIRegs[16] : 0xCC006000;
extern volatile u32 __PIRegs[16] : 0xCC003000;
extern u32 __OSBusClock : 0x800000F8;
extern u32 ResetOccurred_803479B0;
extern s64 LastResetEnd_803479A8;
extern s64 __OSGetSystemTime(void);

void DVDLowReset(void)
{
    u32 reg;
    s64 resetStart;

    __DIRegs[1] = 2;
    reg = __PIRegs[9];
    __PIRegs[9] = (reg & 0xFFFFFFFB) | 1;
    resetStart = __OSGetSystemTime();
    while ((__OSGetSystemTime() - resetStart) <
           (s64)((12 * ((__OSBusClock >> 2) / 125000)) / 8)) {
    }
    __PIRegs[9] = reg | 4 | 1;
    ResetOccurred_803479B0 = 1;
    LastResetEnd_803479A8 = __OSGetSystemTime();
}
