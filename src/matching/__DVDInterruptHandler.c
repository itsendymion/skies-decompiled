typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef signed long long s64;
typedef int BOOL;

typedef void (*DVDLowCallback)(u32 cause);

typedef struct DVDCommand {
    s32 cmd;
    void *addr;
    u32 length;
    u32 offset;
    DVDLowCallback callback;
} DVDCommand;

typedef struct OSContext {
    u8 storage[0x2C8];
} OSContext;

typedef struct OSAlarm {
    u8 storage[0x28];
} OSAlarm;

typedef struct DVDBuffer {
    void *bootFilePosition;
    u32 FSTPosition;
    u32 FSTLength;
} DVDBuffer;

typedef struct DVDLowStorage {
    DVDCommand commandList[3];
    u32 alarmAlignment;
    OSAlarm alarmForWA;
    OSAlarm alarmForTimeout;
    OSAlarm alarmForBreak;
    DVDBuffer prev;
    DVDBuffer curr;
} DVDLowStorage;

extern DVDLowStorage CommandList_80317FD0;
extern volatile BOOL StopAtNextInt_80347998;
extern DVDLowCallback Callback_803479A0;
extern DVDLowCallback lbl_803479A4;
extern volatile s64 LastResetEnd_803479A8;
extern volatile u32 ResetOccurred_803479B0;
extern volatile s32 WaitingCoverClose_803479B4;
extern volatile s32 lbl_803479B8;
extern volatile s64 lbl_803479C8;
extern volatile BOOL lbl_803479D8;
extern volatile s32 NextCommandNumber_803479DC;
extern BOOL lbl_803468A0;
extern volatile u32 __DIRegs[16] : 0xCC006000;
extern u32 __OSBusClock : 0x800000F8;

extern s64 __OSGetSystemTime(void);
extern void fn_802327A8(OSAlarm *alarm);
extern void OSClearContext(OSContext *context);
extern void OSSetCurrentContext(OSContext *context);
extern void fn_80239A4C(void *addr, u32 length, u32 offset,
                       DVDLowCallback callback);
extern void fn_80239E74(u32 offset, DVDLowCallback callback);

static inline BOOL ProcessNextCommand(DVDLowStorage *storage)
{
    s32 n = NextCommandNumber_803479DC;

    if (storage->commandList[n].cmd == 1) {
        ++NextCommandNumber_803479DC;
        fn_80239A4C(storage->commandList[n].addr,
                    storage->commandList[n].length,
                    storage->commandList[n].offset,
                    storage->commandList[n].callback);
        return 1;
    } else if (storage->commandList[n].cmd == 2) {
        ++NextCommandNumber_803479DC;
        fn_80239E74(storage->commandList[n].offset,
                    storage->commandList[n].callback);
        return 1;
    }

    return 0;
}

void __DVDInterruptHandler(s16 unused, OSContext *context)
{
    OSContext exceptionContext;
    u32 cause;
    u32 reg;
    u32 intr;
    u32 mask;
    DVDLowStorage *storage = &CommandList_80317FD0;

    cause = 0;

    if (lbl_803479D8) {
        lbl_803479C8 = __OSGetSystemTime();
        lbl_803468A0 = 0;
        storage->prev.bootFilePosition = storage->curr.bootFilePosition;
        storage->prev.FSTPosition = storage->curr.FSTPosition;
        storage->prev.FSTLength = storage->curr.FSTLength;
        if (StopAtNextInt_80347998 == 1) {
            cause |= 8;
        }
    }
    lbl_803479D8 = 0;
    StopAtNextInt_80347998 = 0;

    reg = __DIRegs[0];
    mask = reg & 0x2A;
    intr = (reg & 0x54) & (mask << 1);
    if (intr & 0x40) {
        cause |= 8;
    }
    if (intr & 0x10) {
        cause |= 1;
    }
    if (intr & 4) {
        cause |= 2;
    }
    if (cause) {
        ResetOccurred_803479B0 = 0;
        fn_802327A8(&storage->alarmForTimeout);
    }
    __DIRegs[0] = intr | mask;

    if (ResetOccurred_803479B0 != 0 &&
        (__OSGetSystemTime() - LastResetEnd_803479A8) <
            (s64)(((__OSBusClock >> 2) / 1000) * 200)) {
        reg = __DIRegs[1];
        mask = reg & 2;
        intr = (reg & 4) & (mask << 1);
        if (intr & 4) {
            if (lbl_803479A4) {
                lbl_803479A4(4);
            }
            lbl_803479A4 = 0;
        }
        __DIRegs[1] = __DIRegs[1];
    } else if (WaitingCoverClose_803479B4) {
        reg = __DIRegs[1];
        mask = reg & 2;
        intr = (reg & 4) & (mask << 1);
        if (intr & 4) {
            cause |= 4;
        }
        __DIRegs[1] = intr | mask;
        WaitingCoverClose_803479B4 = 0;
    } else {
        __DIRegs[1] = 0;
    }

    if ((cause & 8) && lbl_803479B8 == 0) {
        cause &= ~8;
    }
    if (cause & 1) {
        if (ProcessNextCommand(storage)) {
            return;
        }
    } else {
        storage->commandList[0].cmd = -1;
        NextCommandNumber_803479DC = 0;
    }

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    if (cause != 0) {
        DVDLowCallback callback = Callback_803479A0;
        Callback_803479A0 = 0;
        if (callback) {
            callback(cause);
        }
        lbl_803479B8 = 0;
    }
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}
