#include "battle/boot/scene_frame.h"

#define OS_BUS_CLOCK (*(u32*)0x800000F8)

void frame_pacing_wait(void) {
    u32 now;
    u32 delta;

    now = OSGetTick();
    frame_pacing_tick_seconds = now;
    now /= OS_BUS_CLOCK >> 2;
    delta = now - frame_rate_sample_seconds;
    frame_pacing_tick_seconds = now;
    if (delta >= 0x7A120) {
        frame_rate_sample_seconds = now;
        frame_rate_measured = ((u32)main_frame_count - frame_rate_sample_frame) << 1;
        frame_rate_sample_frame = main_frame_count;
    }

    fn_8024F194(video_next_framebuffer, 1);
    video_end_frame();
    loader_clear_pending_flag();

    do {
        loader_step_all(0);
    } while ((fn_8023F704() - frame_start_retrace_count) < 1);

    if (video_unblank_pending != 0) {
        fn_8023F688(0);
        video_unblank_pending = 0;
    }

    fn_8023F614(video_next_framebuffer);
    fn_8023F4E4();
    render_note_frame_end();
    fn_8023E460();

    if (video_next_framebuffer == framebuffer_0) {
        video_next_framebuffer = framebuffer_1;
    } else {
        video_next_framebuffer = framebuffer_0;
    }
}
