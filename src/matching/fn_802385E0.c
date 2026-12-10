typedef int s32;

typedef struct OSCalendarTime {
    s32 sec;
    s32 min;
    s32 hour;
    s32 mday;
    s32 mon;
    s32 year;
    s32 wday;
    s32 yday;
    s32 msec;
    s32 usec;
} OSCalendarTime;

extern s32 lbl_802FA8F8[12];
extern s32 lbl_802FA928[12];

static inline s32 IsLeapYear(s32 year)
{
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

static inline s32 GetLeapDays(s32 year)
{
    if (year < 1) {
        return 0;
    }
    return (year + 3) / 4 - (year - 1) / 100 + (year - 1) / 400;
}

void fn_802385E0(s32 days, OSCalendarTime *calendar)
{
    s32 year;
    s32 yearStart;
    s32 month;
    s32 *monthDays;

    calendar->wday = (days + 6) % 7;
    for (year = days / 365;
         days < (yearStart = year * 365 + GetLeapDays(year)); year--) {
    }

    days -= yearStart;
    calendar->year = year;
    calendar->yday = days;

    monthDays = IsLeapYear(year) ? lbl_802FA928 : lbl_802FA8F8;
    for (month = 12; days < monthDays[--month];) {
    }
    calendar->mon = month;
    calendar->mday = days - monthDays[month] + 1;
}
