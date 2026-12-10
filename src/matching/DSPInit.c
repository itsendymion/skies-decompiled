typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

typedef void *DSPTask;

extern volatile u16 __DSPRegs[] : 0xCC005000;

extern char lbl_802FB1E0[];
extern const char *lbl_80346920;
extern BOOL lbl_80347B68;
extern DSPTask lbl_80347B78;
extern DSPTask lbl_80347B7C;
extern DSPTask lbl_80347B80;
extern DSPTask lbl_80347B84;

void fn_80244010(const char *format, ...);
void OSRegisterVersion(const char *version);
BOOL OSDisableInterrupts(void);
void OSRestoreInterrupts(BOOL enabled);
void *__OSSetInterruptHandler(int interrupt, void *handler);
void __OSUnmaskInterrupts(u32 mask);
void fn_80244060(int interrupt, void *context);

void fn_80243E44(void)
{
    BOOL enabled;
    u16 status;

    fn_80244010(lbl_802FB1E0 + 0x48, lbl_802FB1E0 + 0x68,
                lbl_802FB1E0 + 0x74);

    if (lbl_80347B68 == 1) {
        return;
    }

    OSRegisterVersion(lbl_80346920);
    enabled = OSDisableInterrupts();
    __OSSetInterruptHandler(7, fn_80244060);
    __OSUnmaskInterrupts(0x01000000);

    status = __DSPRegs[5];
    __DSPRegs[5] = (status & ~0xA8) | 0x800;

    status = __DSPRegs[5];
    __DSPRegs[5] = status & ~0xAC;

    lbl_80347B78 = 0;
    lbl_80347B84 = 0;
    lbl_80347B7C = 0;
    lbl_80347B80 = 0;
    lbl_80347B68 = 1;

    OSRestoreInterrupts(enabled);
}
