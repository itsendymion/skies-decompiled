typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern u32 OSGetTick(void);

volatile u16 __DSPRegs[32] : 0xCC005000;

void __OSStopAudioSystem(void) {
    u32 value;

#define waitUntil(load, mask) \
    value = (load);           \
    while (value & (mask)) {  \
        value = (load);       \
    }

    __DSPRegs[5] = 0x804;
    value = __DSPRegs[27];
    __DSPRegs[27] = value & ~0x8000;
    waitUntil(__DSPRegs[5], 0x400);
    waitUntil(__DSPRegs[5], 0x200);
    __DSPRegs[5] = 0x8AC;
    __DSPRegs[0] = 0;

    while (((__DSPRegs[2] << 16) | __DSPRegs[3]) & 0x80000000)
        ;
    value = OSGetTick();
    while ((s32)(OSGetTick() - value) < 0x2C)
        ;
    __DSPRegs[5] |= 1;
    waitUntil(__DSPRegs[5], 1);

#undef waitUntil
}
