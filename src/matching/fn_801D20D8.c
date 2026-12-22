typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;

typedef struct CalendarTime {
    u32 second;
    u32 minute;
    u32 hour;
    u32 month_day;
    u32 month;
    u32 year;
    u32 week_day;
    u32 year_day;
    u32 millisecond;
    u32 microsecond;
} CalendarTime;

extern int devkit_report_enabled;
extern const char video_constants[];
extern u64 OSGetTime(void);
extern void fn_8023877C(u64 time, CalendarTime *calendar);
extern void fn_80252D88(u32 *transform_wait_input, u32 *transform_wait_output,
                        u32 *rasterizer_busy, u32 *clock_count);
extern void fn_8024C980(u8 *active, u8 *bp, u8 *cp, u8 *xf, u8 *vcache);
extern void OSReport(const char *format, ...);

void video_report_hang(void) {
    u32 transform_wait_output;
    u32 transform_wait_input;
    u32 clock_count;
    u32 rasterizer_busy;
    u32 old_transform_wait_output;
    u32 old_transform_wait_input;
    u32 old_clock_count;
    u32 old_rasterizer_busy;
    u8 cp;
    u8 xf;
    u8 active;
    const char *base;
    CalendarTime calendar;
    u32 transform_wait_output_same;
    u32 transform_wait_input_same;
    u32 clock_changed;
    u32 rasterizer_changed;
    u32 clock_diff;
    u32 rasterizer_diff;

    base = video_constants;
    fn_80252D88(&transform_wait_input, &transform_wait_output,
                &rasterizer_busy, &clock_count);
    fn_80252D88(&old_transform_wait_input, &old_transform_wait_output,
                &old_rasterizer_busy, &old_clock_count);

    transform_wait_output_same =
        transform_wait_output == old_transform_wait_output;
    transform_wait_input_same =
        transform_wait_input == old_transform_wait_input;
    clock_diff = old_clock_count - clock_count;
    clock_changed = clock_diff != 0;
    rasterizer_diff = old_rasterizer_busy - rasterizer_busy;
    rasterizer_changed = rasterizer_diff != 0;

    fn_8024C980(&active, &active, &cp, &xf, &active);

    if (devkit_report_enabled != 0) {
        fn_8023877C(OSGetTime(), &calendar);
        OSReport(base + 0x104, calendar.year, calendar.month + 1,
                 calendar.month_day, calendar.hour, calendar.minute,
                 calendar.second);
        OSReport(base + 0x144, cp, xf,
                 transform_wait_output_same, transform_wait_input_same,
                 clock_changed, rasterizer_changed);

        if (!transform_wait_input_same && clock_changed) {
            OSReport(base + 0x160);
        } else if (!transform_wait_output_same &&
                   transform_wait_input_same && clock_changed) {
            OSReport(base + 0x180);
        } else if (!xf && transform_wait_output_same &&
                   transform_wait_input_same && clock_changed) {
            OSReport(base + 0x1A8);
        } else if (cp && xf && transform_wait_output_same &&
                   transform_wait_input_same && clock_changed &&
                   rasterizer_changed) {
            OSReport(base + 0x1D0);
        } else {
            OSReport(base + 0x200);
        }
    }
}
