typedef unsigned int u32;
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
extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 level);
extern s64 __OSGetSystemTime(void);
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

void fn_802327A8(OSAlarm *alarm) {
    OSAlarm *next;
    OSAlarm *prev;
    u32 level = OSDisableInterrupts();

    if (alarm->handler == 0) {
        OSRestoreInterrupts(level);
        return;
    }

    next = alarm->next;
    if (next == 0) {
        AlarmQueue_80347910.tail = alarm->prev;
    } else {
        next->prev = alarm->prev;
    }

    prev = alarm->prev;
    if (prev != 0) {
        prev->next = next;
    } else {
        AlarmQueue_80347910.head = next;
        if (next != 0) {
            SetTimer(next);
        }
    }

    alarm->handler = 0;
    OSRestoreInterrupts(level);
}
