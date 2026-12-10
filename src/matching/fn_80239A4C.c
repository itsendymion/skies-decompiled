typedef unsigned int u32;
typedef unsigned char u8;
typedef signed long long s64;
typedef int BOOL;

typedef void (*DVDLowCallback)(u32 cause);

typedef struct DVDCommand {
    int cmd;
    void *addr;
    u32 length;
    u32 offset;
    DVDLowCallback callback;
} DVDCommand;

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
extern u32 lbl_8034799C;
extern DVDLowCallback Callback_803479A0;
extern volatile s64 lbl_803479D0;
extern volatile BOOL lbl_803479D8;
extern volatile u32 __DIRegs[16] : 0xCC006000;
extern u32 __OSBusClock : 0x800000F8;

extern s64 __OSGetSystemTime(void);
extern void OSCreateAlarm(OSAlarm *alarm);
extern void OSSetAlarm(OSAlarm *alarm, s64 timeout,
                       void (*handler)(OSAlarm *, void *));
extern void AlarmHandlerForTimeout(OSAlarm *alarm, void *context);

static inline void SetTimeoutAlarm(DVDLowStorage *storage, s64 timeout)
{
    OSCreateAlarm(&storage->alarmForTimeout);
    OSSetAlarm(&storage->alarmForTimeout, timeout, AlarmHandlerForTimeout);
}

void fn_80239A4C(void *addr, u32 length, u32 offset,
                 DVDLowCallback callback)
{
    DVDLowStorage *storage = &CommandList_80317FD0;

    StopAtNextInt_80347998 = 0;
    lbl_803479D8 = 1;
    Callback_803479A0 = callback;
    lbl_803479D0 = __OSGetSystemTime();

    __DIRegs[2] = 0xA8000000;
    __DIRegs[3] = offset / 4;
    __DIRegs[4] = length;
    __DIRegs[5] = (u32)addr;
    __DIRegs[6] = length;
    lbl_8034799C = length;
    __DIRegs[7] = 3;

    if (length > 0xA00000) {
        SetTimeoutAlarm(storage, (s64)((__OSBusClock >> 2) * 20));
    } else {
        SetTimeoutAlarm(storage, (s64)((__OSBusClock >> 2) * 10));
    }
}
