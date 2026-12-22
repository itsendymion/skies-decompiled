typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef signed long long s64;
typedef float f32;
typedef double f64;

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    u64 u64;
    s8 s8;
    s16 s16;
    s32 s32;
    s64 s64;
    f32 f32;
    f64 f64;
} PPCWGPipe;

extern void video_retrace_callback(void);
extern void *fn_8023DC88(void *value);
extern void fn_80252530(u32 performance_0, u32 performance_1);

extern volatile PPCWGPipe GXWGFifo : 0xCC008000;

extern int devkit_report_enabled;
extern const char video_watchdog_message1[];
extern const char video_watchdog_message2[];
extern void OSReport(const char *format, ...);

void video_install_watchdog(void) {
    fn_8023DC88(video_retrace_callback);
    fn_80252530(0x23, 0x16);

    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = 0x2402C004;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = 0x23000020;
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u16 = 0;
    GXWGFifo.u16 = 0x1006;
    GXWGFifo.u32 = 0x00084400;

    if (devkit_report_enabled != 0) {
        OSReport(video_watchdog_message1);
        OSReport(video_watchdog_message2);
        OSReport(video_watchdog_message1);
    }
}
