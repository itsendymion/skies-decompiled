typedef unsigned int u32;

typedef struct OSAlarm {
    u32 handler;
    u32 tag;
} OSAlarm;

void OSCreateAlarm(OSAlarm *alarm) {
    alarm->handler = 0;
    alarm->tag = 0;
}
