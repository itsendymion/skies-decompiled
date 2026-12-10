typedef unsigned int u32;

extern u32 fn_80241964(void);
extern u32 fn_80241A4C(void);
extern void fn_80241A5C(u32 value);
extern u32 fn_80241A78(void);
extern void fn_80241A88(u32 value);
extern u32 fn_80241AA4(void);
extern void fn_80241DA0(void);
extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

void fn_80241884(u32 value) {
    volatile u32 *si = (volatile u32 *)0xCC006C00;
    u32 saved_bit0;
    u32 enabled;
    u32 saved_bit1;
    u32 saved_6c04_low;
    u32 saved_6c04_high;

    if (value == fn_80241964()) {
        return;
    }

    *si = *si & ~0x40U;

    if (value != 0) {
        return;
    }

    saved_6c04_low = fn_80241A78();
    saved_6c04_high = fn_80241AA4();
    saved_bit0 = *si & 1;
    saved_bit1 = fn_80241A4C();
    fn_80241A5C(0);
    fn_80241A88(0);

    enabled = OSDisableInterrupts();
    fn_80241DA0();
    *si = (*si & ~0x20U) | 0x20U;
    *si = (*si & ~0x2U) | (saved_bit1 << 1);
    *si = (*si & ~1U) | saved_bit0;
    *si = *si | 0x40U;
    OSRestoreInterrupts(enabled);

    fn_80241A5C(saved_6c04_low);
    fn_80241A88(saved_6c04_high);
}
