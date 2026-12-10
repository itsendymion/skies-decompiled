typedef unsigned int u32;
typedef unsigned char u8;
typedef signed long long s64;
typedef int BOOL;

typedef void (*DVDLowCallback)(u32 cause);

typedef struct OSAlarm {
    u8 storage[0x28];
} OSAlarm;

extern OSAlarm AlarmForTimeout_80318038;
extern volatile BOOL StopAtNextInt_80347998;
extern DVDLowCallback Callback_803479A0;
extern volatile u32 __DIRegs[16] : 0xCC006000;
extern u32 __OSBusClock : 0x800000F8;

extern void OSCreateAlarm(OSAlarm *alarm);
extern void OSSetAlarm(OSAlarm *alarm, s64 timeout,
                       void (*handler)(OSAlarm *, void *));
extern void AlarmHandlerForTimeout(OSAlarm *alarm, void *context);

static inline void SetTimeoutAlarm(s64 timeout)
{
    OSCreateAlarm(&AlarmForTimeout_80318038);
    OSSetAlarm(&AlarmForTimeout_80318038, timeout, AlarmHandlerForTimeout);
}

int fn_80239E74(u32 offset, DVDLowCallback callback)
{
    StopAtNextInt_80347998 = 0;
    Callback_803479A0 = callback;
    __DIRegs[2] = 0xAB000000;
    __DIRegs[3] = offset >> 2;
    __DIRegs[7] = 1;
    SetTimeoutAlarm((s64)((__OSBusClock >> 2) * 10));
    return 1;
}
