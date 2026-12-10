typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern volatile u32 __AIRegs[] : 0xCC006C00;

s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32 enabled);
void fn_80241DA0(void);
void fn_8024179C(u32 state);
u32 fn_80241A4C(void);
void fn_80241A5C(u32 volume);
u32 fn_80241A78(void);
void fn_80241A88(u32 volume);
u32 fn_80241AA4(void);

static inline u32 AIGetStreamPlayState(void)
{
    return __AIRegs[0] & 1;
}

void fn_80241978(u32 rate)
{
    s32 old_interrupts;
    s32 state;
    u32 left;
    u32 right;
    s32 dsp_rate;

    if (rate == fn_80241A4C()) {
        return;
    }

    state = AIGetStreamPlayState();
    left = fn_80241A78();
    right = fn_80241AA4();
    fn_80241A88(0);
    fn_80241A5C(0);
    dsp_rate = __AIRegs[0] & 0x40;
    __AIRegs[0] &= ~0x40;
    old_interrupts = OSDisableInterrupts();
    fn_80241DA0();
    __AIRegs[0] |= dsp_rate;
    __AIRegs[0] = (__AIRegs[0] & ~0x20) | 0x20;
    __AIRegs[0] = (__AIRegs[0] & ~2) | (rate * 2);
    OSRestoreInterrupts(old_interrupts);
    fn_8024179C(state);
    fn_80241A5C(left);
    fn_80241A88(right);
}
