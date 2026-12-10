typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

typedef struct CalendarTime {
    u32 seconds;
    u32 minutes;
    u32 hours;
    u32 day_of_month;
    u32 month;
    u32 year;
    u32 day_of_week;
    u32 padding[4];
} CalendarTime;

typedef struct DateStamp {
    u16 year;
    u8 month;
    u8 day;
    u8 hours;
    u8 minutes;
    u8 seconds;
    u8 day_of_week;
    u8 reserved;
} DateStamp;

extern u64 OSGetTime(void);
extern void fn_8023877C(u64 time, CalendarTime* out);

/* Stores the current OS time as a compact date stamp (year, 1-based month,
   day, h:m:s, weekday). Always returns 1. */
int date_stamp_now(DateStamp* out) {
    CalendarTime time;

    fn_8023877C(OSGetTime(), &time);
    out->year = time.year;
    /* Calendar months are 0-based. */
    out->month = time.month + 1;
    out->day = time.day_of_month;
    out->hours = time.hours;
    out->minutes = time.minutes;
    out->seconds = time.seconds;
    out->day_of_week = time.day_of_week;
    out->reserved = 0;
    return 1;
}
