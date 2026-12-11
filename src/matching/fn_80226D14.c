typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct CaptureCopyFrameImage {
    u8 pad_00[0x04];
    u32 format_04;
    u8 pad_08[0x08];
    u32 width_10;
    u32 height_14;
    u8 pad_18[0x08];
    void *pixels_20;
} CaptureCopyFrameImage;

typedef struct CaptureCopyFrameImageLink {
    u8 pad_00[0x0C];
    CaptureCopyFrameImage *image_0C;
} CaptureCopyFrameImageLink;

typedef struct CaptureCopyFrameResource {
    u8 pad_00[0x08];
    CaptureCopyFrameImageLink *link_08;
} CaptureCopyFrameResource;

extern CaptureCopyFrameResource *default_texture_list;
extern s32 screen_height_pixels;
extern s32 screen_width_pixels;

extern void render_texture_select_list(void *resource);
extern void render_texture_invalidate_entry(s32 mode);
extern void DCInvalidateRange(void *addr, u32 nBytes);
extern void video_end_frame(void);
extern void fn_8024E938(u16 x, u16 y, u16 width, u16 height);
extern void fn_8024EA04(u16 width, u16 height, u32 format, s32 mode);
extern void fn_8024F2F0(void *pixels, s32 mode);
extern void fn_8024E0A0(void);
extern void fn_80250850(void);

void capture_copy_frame(void)
{
    void *pixels = default_texture_list->link_08->image_0C->pixels_20;

    render_texture_select_list(&default_texture_list);
    render_texture_invalidate_entry(0);
    DCInvalidateRange(pixels, 0x100000);
    video_end_frame();
    fn_8024E938(0, 0, screen_width_pixels, screen_height_pixels);
    fn_8024EA04(default_texture_list->link_08->image_0C->width_10, default_texture_list->link_08->image_0C->height_14, (u16)default_texture_list->link_08->image_0C->format_04, 0);
    fn_8024F2F0(pixels, 1);
    fn_8024E0A0();
    fn_80250850();
}
