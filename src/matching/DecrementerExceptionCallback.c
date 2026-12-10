typedef unsigned int u32;
typedef long long s64;

typedef struct OSAlarm OSAlarm;
typedef struct OSContext OSContext;
typedef void (*OSAlarmHandler)(OSAlarm *, OSContext *);

struct OSAlarm {
    OSAlarmHandler handler;
    u32 tag;
    s64 fire;
    OSAlarm *prev;
    OSAlarm *next;
    s64 period;
    s64 start;
};

struct OSContext {
    u32 gpr[32];
    u32 control[4];
    double fpr[32];
    u32 extended[78];
};

typedef struct AlarmQueue {
    OSAlarm *head;
    OSAlarm *tail;
} AlarmQueue;

extern AlarmQueue AlarmQueue_80347910;
extern s64 __OSGetSystemTime(void);
extern void PPCMtdec(u32);
extern void InsertAlarm_80232474(OSAlarm *alarm, s64 fire, OSAlarmHandler handler);
extern void OSDisableScheduler(void);
extern void OSEnableScheduler(void);
extern void OSClearContext(OSContext *context);
extern void OSSetCurrentContext(OSContext *context);
extern void OSLoadContext(OSContext *context);
extern void __OSReschedule(void);

static inline void SetTimer(OSAlarm *alarm) {
    s64 delta = alarm->fire - __OSGetSystemTime();

    if (delta < 0) {
        PPCMtdec(0);
    } else if (delta < 0x80000000LL) {
        PPCMtdec((u32)delta);
    } else {
        PPCMtdec(0x7FFFFFFF);
    }
}

void DecrementerExceptionCallback_802328C4(u32 exception, OSContext *context) {
    OSContext exceptionContext;
    OSAlarm *alarm;
    OSAlarm *nextAlarm;
    OSAlarmHandler handler;
    s64 now = __OSGetSystemTime();

    alarm = AlarmQueue_80347910.head;
    if (alarm == 0) {
        OSLoadContext(context);
    }

    if (now < alarm->fire) {
        SetTimer(alarm);
        OSLoadContext(context);
    }

    nextAlarm = alarm->next;
    AlarmQueue_80347910.head = nextAlarm;
    if (nextAlarm == 0) {
        AlarmQueue_80347910.tail = 0;
    } else {
        nextAlarm->prev = 0;
    }

    handler = alarm->handler;
    alarm->handler = 0;

    if (alarm->period > 0) {
        InsertAlarm_80232474(alarm, 0, handler);
    }

    if (AlarmQueue_80347910.head != 0) {
        SetTimer(AlarmQueue_80347910.head);
    }

    OSDisableScheduler();
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    handler(alarm, context);
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
    OSEnableScheduler();
    __OSReschedule();
    OSLoadContext(context);
}
