typedef unsigned int u32;
typedef unsigned short u16;

extern volatile u16 *__peReg;
extern int lbl_80347BCC;

extern void fn_8024E24C(u32 interrupt, void *context);
extern void fn_8024E2D4(u32 interrupt, void *context);
extern void __OSSetInterruptHandler(u32 interrupt, void (*handler)(u32, void *));
extern void OSInitThreadQueue(void *queue);
extern void __OSUnmaskInterrupts(u32 mask);

void __GXPEInit(void) {
    volatile u16 *reg;
    u32 value;

    __OSSetInterruptHandler(0x12, fn_8024E24C);
    __OSSetInterruptHandler(0x13, fn_8024E2D4);
    OSInitThreadQueue(&lbl_80347BCC);
    __OSUnmaskInterrupts(0x2000);
    __OSUnmaskInterrupts(0x1000);

    reg = __peReg + 5;
    value = *reg;
    value = (value & ~4u) | 4u;
    value = (value & ~8u) | 8u;
    value = (value & ~1u) | 1u;
    value = (value & ~2u) | 2u;
    *reg = (u16)value;
}
