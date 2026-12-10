typedef unsigned int u32;
typedef unsigned long long u64;

typedef struct OSAlarm OSAlarm;
typedef void (*OSAlarmHandler)(OSAlarm *alarm, void *context);
typedef void (*DVDLowCallback)(u32 interrupt_type);

extern OSAlarm AlarmForTimeout_80318038;
extern DVDLowCallback Callback_803479A0;
extern volatile u32 StopAtNextInt_80347998;
extern volatile u32 DVDInterface[] : 0xCC006000;

extern void OSCreateAlarm(OSAlarm *alarm);
extern void OSSetAlarm(OSAlarm *alarm, u64 tick, OSAlarmHandler handler);
extern void AlarmHandlerForTimeout_802399DC(OSAlarm *alarm, void *context);

u32 fn_8023A0F0(void *address, DVDLowCallback callback) {
    u32 tick;

    Callback_803479A0 = callback;
    StopAtNextInt_80347998 = 0;
    DVDInterface[2] = 0x12000000;
    DVDInterface[4] = 0x20;
    DVDInterface[5] = (u32)address;
    DVDInterface[6] = 0x20;
    DVDInterface[7] = 3;

    tick = (*(volatile u32 *)0x800000F8 / 4) * 10;
    OSCreateAlarm(&AlarmForTimeout_80318038);
    OSSetAlarm(&AlarmForTimeout_80318038, tick,
               AlarmHandlerForTimeout_802399DC);
    return 1;
}
