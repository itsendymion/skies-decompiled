typedef unsigned short u16;
typedef unsigned long u32;

extern volatile u16 __VIRegs[0x3B] : 0xCC002000;

extern u32 OSDisableInterrupts(void);
extern void ICFlashInvalidate(void);
extern void Reset(u32 reset_code);

void fn_802364C4(u32 reset_code) {
    OSDisableInterrupts();
    __VIRegs[1] = 0;
    ICFlashInvalidate();
    Reset(reset_code << 3);
}
