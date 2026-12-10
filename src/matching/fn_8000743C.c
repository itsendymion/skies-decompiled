typedef unsigned char u8;
typedef unsigned short u16;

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

/* Compares two date stamps from year down to seconds: 1 if a is later,
   -1 if earlier, 0 if equal. Weekday is ignored. */
int date_stamp_compare(DateStamp* a, DateStamp* b) {
    if (a->year > b->year) {
        return 1;
    }
    if (a->year < b->year) {
        return -1;
    }
    if (a->month > b->month) {
        return 1;
    }
    if (a->month < b->month) {
        return -1;
    }
    if (a->day > b->day) {
        return 1;
    }
    if (a->day < b->day) {
        return -1;
    }
    if (a->hours > b->hours) {
        return 1;
    }
    if (a->hours < b->hours) {
        return -1;
    }
    if (a->minutes > b->minutes) {
        return 1;
    }
    if (a->minutes < b->minutes) {
        return -1;
    }
    if (a->seconds > b->seconds) {
        return 1;
    }
    if (a->seconds < b->seconds) {
        return -1;
    }
    return 0;
}
