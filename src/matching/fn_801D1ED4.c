typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct GXRenderModeObj {
    u32 vi_tv_mode;
    u16 fb_width;
    u16 efb_height;
    u16 xfb_height;
    u16 vi_x_origin;
    u16 vi_y_origin;
    u16 vi_width;
    u16 vi_height;
    u32 xfb_mode;
    u8 field_rendering;
    u8 aa;
    u8 sample_pattern[12][2];
    u8 v_filter[7];
} GXRenderModeObj;

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
} PPCWGPipe;

extern void *video_next_framebuffer;
extern void *framebuffer_1;
extern void *framebuffer_0;
extern GXRenderModeObj *video_render_mode;
extern s32 devkit_report_enabled;
extern const char video_restart_message[];

extern void *fn_8023F680(void);
extern void *fn_8024CC24(void);
extern u32 fn_8024C9D0(void *fifo);
extern u32 fn_8024C9D8(void *fifo);
extern void fn_8023E460(void);
extern void fn_8024DEA8(void);
extern void GXInitFifoBase(void *fifo, void *base, u32 size);
extern void GXSetCPUFifo(void *fifo);
extern void GXSetGPFifo(void *fifo);
extern void video_pick_render_mode(void);
extern void GXInit(void *base, u32 size);
extern void fn_80252390(f32 x, f32 y, f32 width, f32 height, f32 near_z,
                        f32 far_z);
extern void fn_802523B4(u32 x, u32 y, u32 width, u32 height);
extern void fn_8024E8A8(u32 x, u32 y, u32 width, u32 height);
extern void fn_8024E9C8(u16 width, u16 height);
extern f32 fn_8024EBE8(u16 efb_height, u16 xfb_height);
extern void fn_8024EE20(f32 y_scale);
extern void fn_8024EF50(u8 aa, u8 sample_pattern[12][2], u8 vf,
                        u8 v_filter[7]);
extern void fn_8023F614(void *object);
extern void fn_8023F4E4(void);
extern void fn_80252530(u32 performance_0, u32 performance_1);
extern void OSReport(const char *format, ...);

volatile PPCWGPipe GXWGFifo : 0xCC008000;

void video_restart_gx(void) {
    char fifo[0x80];
    void *current_fifo;
    u32 current_base;
    u32 current_size;
    void *base;

    base = fn_8023F680();
    if (base == framebuffer_0) {
        video_next_framebuffer = framebuffer_0;
    } else {
        video_next_framebuffer = framebuffer_1;
    }

    current_fifo = fn_8024CC24();
    current_base = fn_8024C9D0(current_fifo);
    current_size = fn_8024C9D8(current_fifo);
    fn_8023E460();
    fn_8024DEA8();
    GXInitFifoBase(&fifo, base, 0x10000);
    GXSetCPUFifo(&fifo);
    GXSetGPFifo(&fifo);
    video_pick_render_mode();
    GXInit((void *)current_base, current_size);

    if (video_render_mode->field_rendering == 0) {
        f32 x = 0.0f;
        f32 y = 0.0f;
        f32 width = (f32)video_render_mode->fb_width;
        f32 height = (f32)video_render_mode->efb_height;
        f32 near_z = 0.0f;
        f32 far_z = 1.0f;
        fn_80252390(x, y, width, height, near_z, far_z);
    }
    fn_802523B4(0, 0, video_render_mode->fb_width,
                video_render_mode->efb_height);
    fn_8024E8A8(0, 0, video_render_mode->fb_width,
                video_render_mode->efb_height);
    fn_8024E9C8(video_render_mode->fb_width,
                video_render_mode->xfb_height);
    fn_8024EE20(fn_8024EBE8(video_render_mode->efb_height,
                            video_render_mode->xfb_height));
    fn_8024EF50(video_render_mode->aa, video_render_mode->sample_pattern, 1,
                video_render_mode->v_filter);

    fn_8023F614(video_next_framebuffer);
    fn_8023F4E4();
    fn_8023E460();
    if (video_render_mode->vi_tv_mode & 1) {
        fn_8023E460();
    }

    fn_80252530(0x23, 0x16);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = 0x2402C004;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = 0x23000020;
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u16 = 0;
    GXWGFifo.u16 = 0x1006;
    GXWGFifo.u32 = 0x84400;

    if (devkit_report_enabled != 0) {
        OSReport(video_restart_message);
    }
}
