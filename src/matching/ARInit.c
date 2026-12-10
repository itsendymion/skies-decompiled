typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

typedef void (*ARCallback)(void);

extern volatile u16 __DSPRegs[] : 0xCC005000;

__declspec(section ".sdata") extern const char *lbl_80346910;
__declspec(section ".sdata") extern ARCallback lbl_80347B20;
__declspec(section ".sdata") extern u32 lbl_80347B30;
__declspec(section ".sdata") extern u32 lbl_80347B34;
__declspec(section ".sdata") extern u32 *lbl_80347B38;
__declspec(section ".sdata") extern BOOL lbl_80347B3C;

void OSRegisterVersion(const char *version);
BOOL OSDisableInterrupts(void);
void OSRestoreInterrupts(BOOL enabled);
void *__OSSetInterruptHandler(int interrupt, void *handler);
void __OSUnmaskInterrupts(u32 mask);
void fn_802421C8(int interrupt, void *context);
void fn_80242240(void);

u32 fn_802420F4(u32 *stack_index_address, u32 entry_count)
{
    BOOL enabled;
    u16 refresh;

    if (lbl_80347B3C == 1) {
        return 0x4000;
    }

    OSRegisterVersion(lbl_80346910);
    enabled = OSDisableInterrupts();

    lbl_80347B20 = 0;
    __OSSetInterruptHandler(6, fn_802421C8);
    __OSUnmaskInterrupts(0x02000000);

    lbl_80347B30 = 0x4000;
    lbl_80347B34 = entry_count;
    lbl_80347B38 = stack_index_address;

    refresh = (u16)(__DSPRegs[13] & 0xFF);
    __DSPRegs[13] = (u16)((__DSPRegs[13] & ~0xFF) | (refresh & 0xFF));

    fn_80242240();
    lbl_80347B3C = 1;
    OSRestoreInterrupts(enabled);

    return lbl_80347B30;
}
