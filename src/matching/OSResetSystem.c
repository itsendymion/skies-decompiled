typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef struct OSResetFunctionInfo OSResetFunctionInfo;
struct OSResetFunctionInfo {
    s32 (*func)(s32 final);
    OSResetFunctionInfo *prev;
    OSResetFunctionInfo *next;
};

typedef struct {
    OSResetFunctionInfo *head;
    OSResetFunctionInfo *tail;
} OSResetFunctionQueue;

typedef struct OSThread OSThread;
struct OSThread {
    u8 pad0[0x2C8];
    u16 state;
    u8 pad2CA[0x32];
    OSThread *nextActive;
};

typedef struct {
    u8 pad[0x13];
    u8 flags;
} OSSram;

extern OSResetFunctionQueue ResetFunctionQueue_80347958;
extern OSThread *__OSActiveThreadHead_800000DC : 0x800000DC;
extern volatile u16 __VIRegs[0x3B] : 0xCC002000;

extern void OSDisableScheduler(void);
extern void __OSStopAudioSystem(void);
extern s32 __PADDisableRecalibration(s32 disable);
extern s32 __OSSyncSram(void);
extern OSSram *__OSLockSram(void);
extern s32 __OSUnlockSram(s32 commit);
extern s32 OSDisableInterrupts(void);
extern void LCDisable(void);
extern void ICFlashInvalidate(void);
extern void Reset(u32 resetCode);
extern void OSCancelThread(OSThread *thread);
extern void OSEnableScheduler(void);
extern void __OSReboot(u32 resetCode, u32 forceMenu);
extern void *memset(void *dest, s32 value, u32 size);

static inline s32 CallResetFunctionsInline(s32 final)
{
    OSResetFunctionInfo *info;
    s32 err = 0;

    for (info = ResetFunctionQueue_80347958.head; info; info = info->next) {
        err |= !info->func(final);
    }
    err |= !__OSSyncSram();
    if (err) {
        return 0;
    }
    return 1;
}

static inline void CancelThreadsInline(void)
{
    OSThread *thread = __OSActiveThreadHead_800000DC;
    while (thread != 0) {
        OSThread *next = thread->nextActive;
        switch (thread->state) {
        case 1:
        case 4:
            OSCancelThread(thread);
        default:
            break;
        }
        thread = next;
    }
}

void OSResetSystem(s32 reset, u32 resetCode, s32 forceMenu)
{
    s32 rc;
    s32 enabled;
    s32 padcal;
    OSSram *sram;
    u8 unused[8];

    OSDisableScheduler();
    __OSStopAudioSystem();

    if (reset == 2) {
        padcal = __PADDisableRecalibration(1);
    }

    do {
    } while (CallResetFunctionsInline(0) == 0);

    if (reset == 1 && forceMenu != 0) {
        sram = __OSLockSram();
        sram->flags |= 0x40;
        __OSUnlockSram(1);
        do {
        } while (__OSSyncSram() == 0);
    }
    enabled = OSDisableInterrupts();
    rc = CallResetFunctionsInline(1);
    LCDisable();
    if (reset == 1) {
        enabled = OSDisableInterrupts();
        __VIRegs[1] = 0;
        ICFlashInvalidate();
        Reset(resetCode * 8);
    } else if (reset == 0) {
        CancelThreadsInline();
        OSEnableScheduler();
        __OSReboot(resetCode, forceMenu);
    }

    CancelThreadsInline();

    memset((void *)0x80000040, 0, 0x8C);
    memset((void *)0x800000D4, 0, 0x14);
    memset((void *)0x800000F4, 0, 4);
    memset((void *)0x80003000, 0, 0xC0);
    memset((void *)0x800030C8, 0, 0xC);
    memset((void *)0x800030E2, 0, 1);

    __PADDisableRecalibration(padcal);
}
