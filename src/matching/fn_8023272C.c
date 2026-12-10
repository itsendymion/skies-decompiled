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
extern s64 fn_80238588(s64 time);
extern void InsertAlarm_80232474(OSAlarm *alarm, s64 fire, OSAlarmHandler handler);

void fn_8023272C(OSAlarm *alarm, u64 start, u64 period, OSAlarmHandler handler) {
    u32 level = OSDisableInterrupts();

    alarm->period = period;
    alarm->start = fn_80238588(start);
    InsertAlarm_80232474(alarm, 0, handler);
    OSRestoreInterrupts(level);
}
