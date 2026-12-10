typedef unsigned char u8;
typedef unsigned int u32;
typedef int BOOL;

typedef struct SramControlBlock {
    u8 sram[0x40];
    u32 offset;
    BOOL enabled;
    BOOL locked;
    BOOL synchronized;
    void (*callback)(void);
} SramControlBlock;

SramControlBlock Scb_80317580 __attribute__((aligned(32)));

extern void DCInvalidateRange(void* address, u32 size);
extern BOOL EXILock(u32 channel, u32 device, void* callback);
extern BOOL EXISelect(u32 channel, u32 device, u32 frequency);
extern BOOL EXIUnlock(u32 channel);
extern BOOL EXIImm(u32 channel, void* buffer, u32 size, u32 type, void* callback);
extern BOOL EXISync(u32 channel);
extern BOOL EXIDma(u32 channel, void* buffer, u32 size, u32 type, void* callback);
extern BOOL EXIDeselect(u32 channel);

static inline BOOL ReadSram(void* buffer)
{
    u32 command;
    int result;

    DCInvalidateRange(buffer, 0x40);
    if (!EXILock(0, 1, 0)) {
        return 0;
    }
    if (!EXISelect(0, 1, 3)) {
        EXIUnlock(0);
        return 0;
    }
    command = 0x20000100;
    result = 0;
    result |= !EXIImm(0, &command, 4, 1, 0);
    result |= !EXISync(0);
    result |= !EXIDma(0, buffer, 0x40, 0, 0);
    result |= !EXISync(0);
    result |= !EXIDeselect(0);
    EXIUnlock(0);
    return !result;
}

void __OSInitSram(void)
{
    Scb_80317580.locked = Scb_80317580.enabled = 0;
    Scb_80317580.synchronized = ReadSram(&Scb_80317580);
    Scb_80317580.offset = 0x40;
}
