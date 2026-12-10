typedef unsigned int u32;
typedef unsigned long long u64;

typedef struct OSAlarm OSAlarm;
typedef void (*OSAlarmHandler)(OSAlarm *alarm, void *context);

extern OSAlarm play_time_os_alarm;
extern u64 play_time_alarm_start;
extern int play_time_total_seconds;
extern int play_time_seconds;
extern int play_time_counting_paused;

extern void OSCreateAlarm(OSAlarm *alarm);
extern u64 OSGetTime(void);
extern void fn_8023272C(OSAlarm *alarm, u64 start, u64 period, OSAlarmHandler handler);
extern void play_time_alarm(void);

void play_time_start_alarm(void)
{
    OSCreateAlarm(&play_time_os_alarm);
    play_time_alarm_start = OSGetTime();
    fn_8023272C(&play_time_os_alarm, play_time_alarm_start, *(volatile u32 *)0x800000F8 >> 2,
                (OSAlarmHandler)play_time_alarm);
    play_time_total_seconds = 0;
    play_time_seconds = 0;
    play_time_counting_paused = 0;
}
