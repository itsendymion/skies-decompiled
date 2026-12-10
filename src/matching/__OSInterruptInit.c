typedef unsigned int u32;
typedef void (*OSExceptionHandler)(unsigned char exception, void* context);

extern OSExceptionHandler* InterruptHandlerTable_80347930;
extern void* memset(void* destination, int value, unsigned int length);
extern u32 __OSMaskInterrupts(u32 mask);
extern OSExceptionHandler __OSSetExceptionHandler(unsigned char exception,
                                                  OSExceptionHandler handler);
extern void ExternalInterruptHandler_80235D90(unsigned char exception,
                                              void* context);
volatile u32 __PIRegs[12] : 0xCC003000;

void __OSInterruptInit(void)
{
    InterruptHandlerTable_80347930 = (OSExceptionHandler*)0x80003040;
    memset(InterruptHandlerTable_80347930, 0, 0x80);

    *(u32*)0x800000C4 = 0;
    *(u32*)0x800000C8 = 0;
    __PIRegs[1] = 0xF0;

    __OSMaskInterrupts(0xFFFFFFE0);
    __OSSetExceptionHandler(4, ExternalInterruptHandler_80235D90);
}
