typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern void *OSGetArenaHi(void);
extern void *memcpy(void *dest, const void *src, unsigned long n);
extern void DCFlushRange(void *address, u32 nBytes);
extern u32 OSGetTick(void);
extern u8 DSPInitCode_802F9600[];
extern volatile u16 DSP_REGS[] : 0xCC005000;

#define DSP_WORK_BUFFER ((void *)0x81000000)

void __OSInitAudioSystem(void) {
    u8 errFlag;
    u16 reg16;
    u32 start_tick;

    memcpy((void *)((int)OSGetArenaHi() - 128), DSP_WORK_BUFFER, 128);
    memcpy(DSP_WORK_BUFFER, &DSPInitCode_802F9600, 128);
    DCFlushRange(DSP_WORK_BUFFER, 128);

    DSP_REGS[9] = 0x43;
    DSP_REGS[5] = 0x8AC;
    DSP_REGS[5] |= 1;
    while (DSP_REGS[5] & 1)
        ;
    DSP_REGS[0] = 0;
    while (((DSP_REGS[2] << 16) | DSP_REGS[3]) & 0x80000000)
        ;
    *(u32 *)&DSP_REGS[16] = 0x1000000;
    *(u32 *)&DSP_REGS[18] = 0;
    *(u32 *)&DSP_REGS[20] = 0x20;

    reg16 = DSP_REGS[5];
    while (!(reg16 & 0x20))
        reg16 = DSP_REGS[5];
    DSP_REGS[5] = reg16;

    start_tick = OSGetTick();
    while ((s32)(OSGetTick() - start_tick) < 0x892)
        ;

    *(u32 *)&DSP_REGS[16] = 0x1000000;
    *(u32 *)&DSP_REGS[18] = 0;
    *(u32 *)&DSP_REGS[20] = 0x20;

    reg16 = DSP_REGS[5];
    while (!(reg16 & 0x20)) {
        reg16 = DSP_REGS[5];
    }
    DSP_REGS[5] = reg16;

    DSP_REGS[5] &= ~0x800;
    while (DSP_REGS[5] & 0x400)
        ;
    DSP_REGS[5] &= ~4;
    errFlag = 0;

    reg16 = DSP_REGS[2];
    while (!(reg16 & 0x8000)) {
        reg16 = DSP_REGS[2];
    }

    if (((u32)((reg16 << 16) | DSP_REGS[3]) + 0x7FAC0000U) != 0x4348) {
    }

    reg16 != 42069;
    DSP_REGS[5] |= 4;
    DSP_REGS[5] = 0x8AC;
    DSP_REGS[5] |= 1;
    while (DSP_REGS[5] & 1)
        ;

    memcpy(DSP_WORK_BUFFER, (void *)((int)OSGetArenaHi() - 128), 128);
}
