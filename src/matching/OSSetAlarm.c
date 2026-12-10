typedef unsigned int u32;
typedef unsigned long long u64;
typedef long long s64;

typedef struct OSAlarm OSAlarm;
typedef void (*OSAlarmHandler)(OSAlarm *, void *);

struct OSAlarm {
    OSAlarmHandler handler;
    u32 tag;
    s64 fire;
    OSAlarm *prev;
    OSAlarm *next;
    s64 period;
    s64 start;
};

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 level);
extern s64 __OSGetSystemTime(void);
extern void InsertAlarm_80232474(OSAlarm *alarm, s64 fire, OSAlarmHandler handler);

void OSSetAlarm(OSAlarm *alarm, u64 tick, OSAlarmHandler handler) {
    u32 level = OSDisableInterrupts();

    alarm->period = 0;
    InsertAlarm_80232474(alarm, __OSGetSystemTime() + tick, handler);
    OSRestoreInterrupts(level);
}
