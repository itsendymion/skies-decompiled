typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef void (*OSInterruptHandler)(s32 interrupt, void *context);
typedef void (*EXICallback)(s32 chan, void *context);
typedef struct EXIControl {
    EXICallback exiCallback;
    EXICallback tcCallback;
    EXICallback extCallback;
    volatile u32 state;
    s32 immLen;
    u8 *immBuf;
    u32 dev;
    u32 id;
    s32 idTime;
    s32 items;
    struct { u32 dev; EXICallback callback; } queue[3];
} EXIControl;

extern char *__EXIVersion;
extern EXIControl Ecb_8031D648[3];
extern s32 __EXIProbeStartTime[2] : 0x800030C0;
extern volatile u32 __EXIRegs[15] : 0xCC006800;
extern void OSRegisterVersion(char *version);
extern u32 __OSMaskInterrupts(u32 mask);
extern void __OSSetInterruptHandler(s32 interrupt, OSInterruptHandler handler);
extern u32 OSGetConsoleType(void);
extern s32 __EXIProbe_80263D0C(s32 chan);
extern void EXIIntrruptHandler(s32 interrupt, void *context);
extern void TCIntrruptHandler_80264480(s32 interrupt, void *context);
extern void EXTIntrruptHandler(s32 interrupt, void *context);

#define EXI_REG(chan, idx) __EXIRegs[(chan) * 5 + (idx)]

#pragma scheduling off
void EXIInit(void)
{
    OSRegisterVersion(__EXIVersion);
    __OSMaskInterrupts(0x7F8000);

    EXI_REG(0, 0) = 0;
    EXI_REG(1, 0) = 0;
    EXI_REG(2, 0) = 0;
    EXI_REG(0, 0) = 0x2000;

    __OSSetInterruptHandler(9, EXIIntrruptHandler);
    __OSSetInterruptHandler(10, TCIntrruptHandler_80264480);
    __OSSetInterruptHandler(11, EXTIntrruptHandler);
    __OSSetInterruptHandler(12, EXIIntrruptHandler);
    __OSSetInterruptHandler(13, TCIntrruptHandler_80264480);
    __OSSetInterruptHandler(14, EXTIntrruptHandler);
    __OSSetInterruptHandler(15, EXIIntrruptHandler);
    __OSSetInterruptHandler(16, TCIntrruptHandler_80264480);

    if (OSGetConsoleType() & 0x10000000) {
        __EXIProbeStartTime[0] = __EXIProbeStartTime[1] = 0;
        Ecb_8031D648[0].idTime = Ecb_8031D648[1].idTime = 0;
        __EXIProbe_80263D0C(0);
        __EXIProbe_80263D0C(1);
    }
}
#pragma scheduling reset
