typedef unsigned int u32;

typedef struct VideoShowFrameFlags {
    u32 value_00;
} VideoShowFrameFlags;

extern void *video_next_framebuffer;
extern VideoShowFrameFlags *video_render_mode;

extern void fn_8023F614(void *object);
extern void fn_8023F4E4(void);
extern void fn_8023E460(void);

void video_show_frame(void) {
    fn_8023F614(video_next_framebuffer);
    fn_8023F4E4();
    fn_8023E460();
    if (video_render_mode->value_00 & 1) {
        fn_8023E460();
    }
}
