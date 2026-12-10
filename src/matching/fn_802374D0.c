typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef struct SramControl {
    u8 sram[0x40];
    u32 offset;
    u32 enabled;
    s32 locked;
    u32 sync;
    void (*callback)(void);
} SramControl;

extern SramControl Scb_80317580;
extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);
extern s32 fn_80236EA4(s32 commit, u32 offset);

static inline void *LockSram(SramControl *control, u32 offset)
{
    u32 enabled = OSDisableInterrupts();
    s32 *locked = &control->locked;

    if (*locked) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    control->enabled = enabled;
    *locked = 1;
    return &control->sram[offset];
}

void fn_802374D0(s32 channel, u16 id)
{
    SramControl *control = &Scb_80317580;
    u16 *sram = LockSram(control, 0x14);
    u16 current = sram[channel + 0xE];

    if (current != id) {
        sram[channel + 0xE] = id;
        fn_80236EA4(1, 0x14);
        return;
    }
    fn_80236EA4(0, 0x14);
}
