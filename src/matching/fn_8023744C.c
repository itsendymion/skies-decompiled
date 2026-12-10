typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef struct OSSram {
    u16 check_sum;
    u16 inverse_check_sum;
    u32 ead0;
    u32 ead1;
    u32 counter_bias;
    signed char display_offset_h;
    u8 ntd;
    u8 language;
    u8 flags;
} OSSram;

typedef struct OSSramEx {
    u8 flashID[2][12];
    u32 wirelessKeyboardID;
    u16 wirelessPadID[4];
} OSSramEx;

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

static inline void *LockSram(u32 offset)
{
    SramControl *control = &Scb_80317580;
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

inline OSSramEx *__OSLockSramEx(void)
{
    return LockSram(sizeof(OSSram));
}

u16 fn_8023744C(s32 channel)
{
    OSSramEx *sram;
    u16 id;

    sram = __OSLockSramEx();
    id = sram->wirelessPadID[channel];
    fn_80236EA4(0, 0x14);
    return id;
}
