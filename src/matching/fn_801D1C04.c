typedef unsigned int u32;
typedef signed int s32;

typedef struct GXRenderModeObj {
    u32 vi_tv_mode;
    unsigned short fb_width;
    unsigned short efb_height;
    unsigned short xfb_height;
    unsigned short vi_x_origin;
    unsigned short vi_y_origin;
    unsigned short vi_width;
    unsigned short vi_height;
    u32 xfb_mode;
    unsigned char field_rendering;
    unsigned char aa;
    unsigned char sample_pattern[12][2];
    unsigned char v_filter[7];
} GXRenderModeObj;

extern const char video_constants[];
extern GXRenderModeObj pal_render_mode;
extern GXRenderModeObj ntsc_render_mode;
extern GXRenderModeObj mpal_render_mode;
extern GXRenderModeObj *video_render_mode;
extern GXRenderModeObj video_render_mode_buffer;
extern s32 devkit_report_enabled;

extern s32 VIGetTvFormat(void);
extern void OSReport(const char *format, ...);
extern void boot_report_fatal_error(const char *file, s32 line, const char *format, ...);
extern void fn_8024E788(GXRenderModeObj *mode, GXRenderModeObj *xfb,
                        unsigned short arg2, unsigned short arg3);
extern void fn_8023E928(GXRenderModeObj *mode);

void video_pick_render_mode(void) {
    const char *base;
    const char *formats[6];
    s32 format;

    base = video_constants;
    formats[0] = *(const char **)(base + 0x24);
    formats[1] = *(const char **)(base + 0x28);
    formats[2] = *(const char **)(base + 0x2C);
    formats[3] = *(const char **)(base + 0x30);
    formats[4] = *(const char **)(base + 0x34);
    formats[5] = *(const char **)(base + 0x38);

    format = VIGetTvFormat();
    if (devkit_report_enabled != 0) {
        OSReport(base + 0x3C, formats[format]);
    }

    switch (format) {
    case 0:
        video_render_mode = (GXRenderModeObj *)&ntsc_render_mode;
        break;
    case 2:
        video_render_mode = (GXRenderModeObj *)&mpal_render_mode;
        break;
    case 1:
        video_render_mode = &pal_render_mode;
        break;
    default:
        video_render_mode = 0;
        boot_report_fatal_error(base + 0x4C, 0x28B, base + 0x58);
        break;
    }

    fn_8024E788(video_render_mode, &video_render_mode_buffer, 0, 0);
    video_render_mode = &video_render_mode_buffer;
    fn_8023E928(video_render_mode);
}
