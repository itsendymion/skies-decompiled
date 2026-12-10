typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

typedef struct OSSram {
    u16 checkSum;
    u16 checkSumInv;
    u32 ead0;
    u32 ead1;
    u32 counterBias;
    s8 displayOffsetH;
    u8 ntd;
    u8 language;
    u8 flags;
} OSSram;

typedef struct SramControl {
    u8 sram[0x40];
    u32 offset;
    BOOL enabled;
    BOOL locked;
    BOOL sync;
    void (*callback)(void);
} SramControl;

typedef void (*EXICallback)(s32 channel, void *context);

extern SramControl Scb_80317580;
extern void fn_80236B40(s32 channel, void *context);
extern BOOL EXILock(s32 channel, s32 device, EXICallback callback);
extern BOOL EXISelect(s32 channel, s32 device, s32 frequency);
extern void EXIUnlock(s32 channel);
extern BOOL EXIImm(s32 channel, void *buffer, s32 length, s32 type,
                   void (*callback)(void));
extern BOOL EXISync(s32 channel);
extern BOOL fn_80263884(s32 channel, void *buffer, s32 length, s32 type);
extern BOOL EXIDeselect(s32 channel);
extern void OSRestoreInterrupts(BOOL enabled);

static inline BOOL WriteSram(void *buffer, unsigned long offset,
                             unsigned long size)
{
    int err;
    unsigned long command;

    if (!EXILock(0, 1, fn_80236B40)) {
        return 0;
    }
    if (!EXISelect(0, 1, 3)) {
        EXIUnlock(0);
        return 0;
    }

    offset <<= 6;
    command = (offset + 0x100) | 0xA0000000;
    err = 0;
    err |= !EXIImm(0, &command, 4, 1, 0);
    err |= !EXISync(0);
    err |= !fn_80263884(0, buffer, size, 1);
    err |= !EXIDeselect(0);
    EXIUnlock(0);
    return !err;
}

s32 fn_80236EA4(s32 commit, u32 offset)
{
    SramControl *control = &Scb_80317580;
    unsigned short *p;

    if (commit != 0) {
        if (offset == 0) {
            OSSram *sram = (OSSram *)control->sram;

            if (2u < (sram->flags & 3)) {
                sram->flags &= ~3;
            }

            sram->checkSum = sram->checkSumInv = 0;
            for (p = (unsigned short *)&sram->counterBias;
                 p < (u16 *)&control->sram[sizeof(OSSram)]; p++) {
                sram->checkSum += *p;
                sram->checkSumInv += ~(*p);
            }
        }
        {
            u32 *controlOffset;
            u32 currentOffset = *(controlOffset = &control->offset);

            if (offset < currentOffset) {
                *controlOffset = offset;
            }
            control->sync =
                WriteSram(&control->sram[*controlOffset], *controlOffset,
                          0x40 - *controlOffset);
            if (control->sync != 0) {
                *controlOffset = 0x40;
            }
        }
    }
    control->locked = 0;
    OSRestoreInterrupts(control->enabled);
    return control->sync;
}
