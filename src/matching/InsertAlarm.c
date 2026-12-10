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

typedef struct AlarmQueue {
    OSAlarm *head;
    OSAlarm *tail;
} AlarmQueue;

extern AlarmQueue AlarmQueue_80347910;
extern s64 __OSGetSystemTime(void);
extern s64 fn_8025A41C(s64, s64);
extern void PPCMtdec(u32);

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

void InsertAlarm_80232474(OSAlarm *alarm, s64 fire, OSAlarmHandler handler) {
    OSAlarm *next;

    if (alarm->period > 0) {
        s64 now = __OSGetSystemTime();
        s64 period;
        fire = alarm->start;
        if (fire < now) {
            period = alarm->period;
            fire += period * (fn_8025A41C(now - alarm->start, period) + 1);
        }
    }

    alarm->handler = handler;
    alarm->fire = fire;

    for (next = AlarmQueue_80347910.head; next != 0; next = next->next) {
        if (fire < next->fire) {
            alarm->prev = next->prev;
            next->prev = alarm;
            alarm->next = next;
            if (alarm->prev != 0) {
                alarm->prev->next = alarm;
            } else {
                AlarmQueue_80347910.head = alarm;
                SetTimer(alarm);
            }
            return;
        }
    }

    alarm->next = 0;
    next = AlarmQueue_80347910.tail;
    AlarmQueue_80347910.tail = alarm;
    alarm->prev = next;
    if (next != 0) {
        next->next = alarm;
    } else {
        AlarmQueue_80347910.tail = alarm;
        AlarmQueue_80347910.head = alarm;
        SetTimer(alarm);
    }
}
