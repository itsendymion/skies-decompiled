typedef unsigned int u32;

extern int devkit_report_enabled;
extern char video_fifo_message[];

extern void* fn_8023F680(void);
extern void fn_8024E020(void);
extern void* fn_8024CC24(void);
extern void GXInitFifoBase(void* fifo, void* base, u32 size);
extern void GXSetCPUFifo(void* fifo);
extern void GXSetGPFifo(void* fifo);
extern void fn_8024C5F0(void* fifo, u32 arg0, u32 arg1);
extern void OSReport(char* fmt, ...);

void video_reset_fifo_pointers(u32 arg0, u32 arg1) {
    char fifo[0x80];
    void* base;
    void* current;

    base = fn_8023F680();
    fn_8024E020();
    current = fn_8024CC24();
    GXInitFifoBase(fifo, base, 0x10000);
    GXSetCPUFifo(fifo);
    GXSetGPFifo(fifo);
    fn_8024C5F0(current, arg0, arg1);
    GXSetCPUFifo(current);
    GXSetGPFifo(current);

    if (devkit_report_enabled != 0) {
        OSReport(video_fifo_message, arg0, arg1);
    }
}
