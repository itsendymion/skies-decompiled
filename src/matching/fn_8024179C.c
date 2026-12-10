typedef unsigned int u32;

extern u32 fn_80241874(void);
extern u32 fn_80241A4C(void);
extern void fn_80241A5C(u32 value);
extern u32 fn_80241A78(void);
extern void fn_80241A88(u32 value);
extern u32 fn_80241AA4(void);
extern void fn_80241DA0(void);
extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

void fn_8024179C(u32 value) {
    volatile u32 *si = (volatile u32 *)0xCC006C00;
    u32 enabled;
    u32 saved_6c04_high;

    if (value == fn_80241874()) {
        return;
    }

    if (fn_80241A4C() == 0) {
        if (value == 1) {
            saved_6c04_high = fn_80241AA4();
            value = fn_80241A78();
            fn_80241A88(0);
            fn_80241A5C(0);

            enabled = OSDisableInterrupts();
            fn_80241DA0();
            *si = (*si & ~0x20U) | 0x20U;
            *si = (*si & ~1U) | 1U;
            OSRestoreInterrupts(enabled);

            fn_80241A5C(saved_6c04_high);
            fn_80241A88(value);
            return;
        }
    }

    *si = (*si & ~1U) | value;
}
