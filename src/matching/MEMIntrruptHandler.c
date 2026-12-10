typedef unsigned short u16;
typedef unsigned int u32;

typedef struct OSContext OSContext;
typedef void (*OSErrorHandler)(u16 exception, ...);

extern OSErrorHandler __OSErrorTable[];
extern void __OSUnhandledException(u16 exception, OSContext* context, u32 cause, u32 address);

volatile u16 __MEMRegs[64] : 0xCC004000;

void MEMIntrruptHandler_80235E4C(u32 interrupt, OSContext* context)
{
    u32 cause = __MEMRegs[0xF];
    u32 address = ((__MEMRegs[0x12] & 0x3FF) << 16) | __MEMRegs[0x11];
    __MEMRegs[0x10] = 0;

    if (__OSErrorTable[0xF] != 0) {
        __OSErrorTable[0xF](0xF, context, cause, address);
        return;
    }

    __OSUnhandledException(0xF, context, cause, address);
}
