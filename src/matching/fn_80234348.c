typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef int s32;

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

extern s32 VIGetTvFormat(void);
extern void fn_8023E928(GXRenderModeObj *mode);
extern void fn_8023F150(u32 x, u32 y, u32 width, u32 height);
extern volatile u16 VIControl : 0xCC00206C;

void fn_80234348(u16 width, u16 height)
{
    GXRenderModeObj mode;
    s32 format;

    mode.fb_width = width;
    mode.efb_height = 480;
    mode.xfb_height = height;
    mode.vi_x_origin = 40;
    mode.vi_width = 640;
    mode.vi_height = height;

    format = VIGetTvFormat();
    if (format == 2) {
        goto ntsc;
    }
    if (format >= 2) {
        goto check_eurgb;
    }
    if (format == 0) {
        goto ntsc;
    }
    if (format >= 0) {
        goto pal;
    }
    goto finish;

check_eurgb:
    if (format == 5) {
        goto eurgb;
    }
    goto finish;

ntsc:
    if (VIControl & 1) {
        mode.vi_tv_mode = 2;
        mode.vi_y_origin = 0;
        mode.xfb_mode = 0;
    } else {
        mode.vi_tv_mode = 0;
        mode.vi_y_origin = 0;
        mode.xfb_mode = 1;
    }
    goto finish;

eurgb:
    mode.vi_tv_mode = 20;
    mode.vi_y_origin = 0;
    mode.xfb_mode = 1;
    goto finish;

pal:
    mode.vi_tv_mode = 4;
    mode.vi_y_origin = 47;
    mode.xfb_mode = 1;

finish:
    fn_8023E928(&mode);
    fn_8023F150(0, 0, 640, 480);
}
