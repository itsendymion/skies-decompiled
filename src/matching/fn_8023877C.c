typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;

typedef struct OSCalendarTime {
    s32 second;
    s32 minute;
    s32 hour;
    s32 monthDay;
    s32 month;
    s32 year;
    s32 weekDay;
    s32 yearDay;
    s32 millisecond;
    s32 microsecond;
} OSCalendarTime;

extern u32 __OSBusClock : 0x800000F8;
extern void fn_802385E0(s32 days, OSCalendarTime *calendar);

void fn_8023877C(s64 ticks, OSCalendarTime *calendar) {
    s32 days;
    s32 seconds;
    s64 remainder;

    remainder = ticks % (__OSBusClock >> 2);
    if (remainder < 0) {
        remainder += __OSBusClock >> 2;
    }

    calendar->microsecond =
        (remainder * 8 / ((__OSBusClock >> 2) / 125000)) % 1000;
    calendar->millisecond =
        (remainder / ((__OSBusClock >> 2) / 1000)) % 1000;

    ticks -= remainder;
    days = ticks / (__OSBusClock >> 2) / 86400 + 0xB2575;
    seconds = ticks / (__OSBusClock >> 2) % 86400;
    if (seconds < 0) {
        days--;
        seconds += 86400;
    }

    fn_802385E0(days, calendar);
    calendar->hour = seconds / 60 / 60;
    calendar->minute = seconds / 60 % 60;
    calendar->second = seconds % 60;
}
