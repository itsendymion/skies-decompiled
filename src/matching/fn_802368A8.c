typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long long s64;
typedef int BOOL;

extern BOOL lbl_80347964;
extern BOOL lbl_80347968;
extern s64 lbl_80347970;
extern s64 lbl_80347978;
extern s64 __OSStartTime;
extern u8 GameChoice_800030E3 : 0x800030E3;
extern volatile u32 __PIRegs[16] : 0xCC003000;
extern u32 __OSBusClock : 0x800000F8;

extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);
extern s64 __OSGetSystemTime(void);

BOOL fn_802368A8(void)
{
    BOOL enabled = OSDisableInterrupts();
    BOOL state;
    s64 now = __OSGetSystemTime();
    u32 reg = __PIRegs[0];

    if (!(reg & 0x00010000)) {
        if (!lbl_80347964) {
            lbl_80347964 = 1;
            state = lbl_80347970 ? 1 : 0;
            lbl_80347978 = now;
        } else {
            state = lbl_80347970 ||
                    ((s64)((100 * ((__OSBusClock >> 2) / 125000)) / 8) <
                     now - lbl_80347978)
                        ? 1
                        : 0;
        }
    } else if (lbl_80347964) {
        lbl_80347964 = 0;
        state = lbl_80347968;
        if (state) {
            lbl_80347970 = now;
        } else {
            lbl_80347970 = 0;
        }
    } else if (lbl_80347970 &&
               (now - lbl_80347970) <
                   (s64)(((__OSBusClock >> 2) / 1000) * 40)) {
        state = 1;
    } else {
        state = 0;
        lbl_80347970 = 0;
    }

    lbl_80347968 = state;

    if (GameChoice_800030E3 & 0x3F) {
        s64 fire = (GameChoice_800030E3 & 0x3F) * 60;
        fire = __OSStartTime + fire * (__OSBusClock >> 2);
        if (fire < now) {
            now -= fire;
            now = (now / (__OSBusClock >> 2)) / 2;
            if ((now & 1) == 0) {
                state = 1;
            } else {
                state = 0;
            }
        }
    }

    OSRestoreInterrupts(enabled);
    return state;
}
