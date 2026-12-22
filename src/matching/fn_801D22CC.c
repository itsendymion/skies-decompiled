typedef unsigned int u32;

extern u32 video_end_wait_retraces;
extern int devkit_report_enabled;
extern char video_end_frame_message[];
extern char video_fifo_message[];

extern void fn_8024DF5C(u32 value);
extern void video_report_hang(void);
extern void video_restart_gx(void);
extern void *fn_8023F680(void);
extern void fn_8024E020(void);
extern void *fn_8024CC24(void);
extern void GXInitFifoBase(void *fifo, void *base, u32 size);
extern void GXSetCPUFifo(void *fifo);
extern void GXSetGPFifo(void *fifo);
extern void fn_8024C5F0(void *fifo, u32 hiWaterMark, u32 loWaterMark);
extern u32 fn_8024E014(void);
extern void OSReport(char *fmt, ...);

void video_end_frame(void) {
    char fifo[0x80];
    void *base;
    void *current;
    int reinitialized;

    reinitialized = 0;
    video_end_wait_retraces = 0;
    fn_8024DF5C(0xB00B);
    goto poll;

    for (;;) {
        if (video_end_wait_retraces < 2) {
            goto poll;
        }

        if (devkit_report_enabled != 0) {
            OSReport(video_end_frame_message);
        }

        reinitialized = 1;
        video_report_hang();
        video_restart_gx();
        base = fn_8023F680();
        fn_8024E020();
        current = fn_8024CC24();
        GXInitFifoBase(fifo, base, 0x10000);
        GXSetCPUFifo(fifo);
        GXSetGPFifo(fifo);
        fn_8024C5F0(current, 0x3C000, 0x10000);
        GXSetCPUFifo(current);
        GXSetGPFifo(current);

        if (devkit_report_enabled != 0) {
            OSReport(video_fifo_message, 0x3C000, 0x10000);
        }

    poll:
        if ((fn_8024E014() & 0xFFFF) == 0xB00B || reinitialized != 0) {
            break;
        }
    }
}
