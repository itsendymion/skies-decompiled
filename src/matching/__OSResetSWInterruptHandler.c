typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef int BOOL;

typedef void (*OSResetCallback)(void);

extern OSResetCallback lbl_80347960;
extern BOOL lbl_80347964;
extern BOOL lbl_80347968;
extern s64 lbl_80347978;
extern volatile u32 __PIRegs[16] : 0xCC003000;
extern u32 __OSBusClock : 0x800000F8;

extern s64 __OSGetSystemTime(void);
extern u32 __OSMaskInterrupts(u32 mask);

void __OSResetSWInterruptHandler(s32 interrupt, void *context)
{
    OSResetCallback callback;

    lbl_80347978 = __OSGetSystemTime();
    while ((__OSGetSystemTime() - lbl_80347978) <
               (s64)((100 * ((__OSBusClock >> 2) / 125000)) / 8) &&
           !(__PIRegs[0] & 0x00010000)) {
    }

    if (!(__PIRegs[0] & 0x00010000)) {
        lbl_80347968 = lbl_80347964 = 1;
        __OSMaskInterrupts(0x0200);
        if (lbl_80347960) {
            callback = lbl_80347960;
            lbl_80347960 = 0;
            callback();
        }
    }
    __PIRegs[0] = 2;
}
