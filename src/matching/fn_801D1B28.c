typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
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

extern GXRenderModeObj *video_render_mode;

extern void fn_80252390(f32 x, f32 y, f32 width, f32 height, f32 near_z,
                        f32 far_z);
extern void fn_802523B4(u32 x, u32 y, u32 width, u32 height);
extern void fn_8024E8A8(u32 x, u32 y, u32 width, u32 height);
extern void fn_8024E9C8(u16 width, u16 height);
extern f32 fn_8024EBE8(u16 efb_height, u16 xfb_height);
extern void fn_8024EE20(f32 y_scale);
extern void fn_8024EF50(u8 aa, u8 sample_pattern[12][2], u8 vf,
                        u8 v_filter[7]);

void video_give_render_mode(void) {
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
}
