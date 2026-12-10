typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct GXColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} GXColor;

/* Viewport extent block: width and height at 0x28/0x2C. */
typedef struct ViewExtent {
    u8 pad_00[0x28];
    f32 width;
    f32 height;
} ViewExtent;

/* Shared render state: saved z-mode (0x00..0x04) and blend mode (0x22..0x28). */
typedef struct RenderState {
    u16 z_compare_enable;
    u16 z_function;
    u16 z_update_enable;
    u8 pad_06[0x1C];
    u16 blend_type;
    u16 blend_src_factor;
    u16 blend_dst_factor;
    u16 blend_op;
} RenderState;

extern ViewExtent projection_state;
extern RenderState render_state_current;
extern u32 screen_filter_second_texture[];
extern GXColor clear_colour;
extern GXColor screen_filter_tint;
extern s32 screen_filter_copy_format;
extern void *screen_filter_second_buffer;

extern void fn_8024E938(u16 left, u16 top, u16 width, u16 height);
extern void fn_8024EA04(u16 width, u16 height, u32 arg2, u8 arg3);
extern void fn_8024F2F0(void *destination, u8 clear);
extern void fn_80251B04(u8 compare_enable, u32 function, u8 update_enable);
extern void fn_80251A58(u32 type, u32 src_factor, u32 dst_factor, u32 op);
extern void fn_8024E0A0(void);
extern void fn_8024E0C4(void);
extern void fn_80250850(void);
extern void fn_802504A4(void *object, u32 texture_map);
extern void screen_filter_draw_two_copies(void);
extern void screen_filter_draw_one_copy(void);
extern void fn_8024EEE8(GXColor clear_color, u32 clear_depth);
extern void render_forget_loaded_state(void);

/* Store the 0..1 RGB tint as an opaque byte colour, run the display setup for the
 * current mode, then restore the saved blend and z modes. */
void screen_filter_apply(f32 red, f32 green, f32 blue)
{
    screen_filter_tint.r = 255.0f * red;
    screen_filter_tint.g = 255.0f * green;
    screen_filter_tint.b = 255.0f * blue;
    screen_filter_tint.a = 0xFF;
    fn_8024E938(0, 0, projection_state.width, projection_state.height);
    fn_8024EA04(projection_state.width, projection_state.height, 0x28, 0);
    if (screen_filter_copy_format == 1) {
        fn_8024F2F0(screen_filter_second_buffer, 0);
    } else {
        fn_8024F2F0(screen_filter_second_buffer, 1);
    }
    fn_80251B04(0, 7, 0);
    fn_80251A58(1, 1, 0, 0);
    fn_8024E0A0();
    fn_8024E0C4();
    fn_80250850();
    fn_802504A4(screen_filter_second_texture, 3);
    if (screen_filter_copy_format == 1) {
        screen_filter_draw_two_copies();
    } else {
        screen_filter_draw_one_copy();
    }
    fn_8024EEE8(clear_colour, 0xFFFFFF);
    fn_80251A58(render_state_current.blend_type, render_state_current.blend_src_factor,
                render_state_current.blend_dst_factor, render_state_current.blend_op);
    fn_80251B04(render_state_current.z_compare_enable, render_state_current.z_function,
                render_state_current.z_update_enable);
    render_forget_loaded_state();
}
