typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct GXColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} GXColor;

extern int screen_filter_inverted;
extern GXColor screen_filter_tev_colour;
extern u32 screen_filter_first_texture[];
extern GXColor screen_filter_tint;
extern f32 projection_state[];

extern void view_load_screen_projection(void);
extern void fn_8024D25C(void);
extern void fn_8024CD94(u32 selector, u32 value);
extern void fn_8024DD6C(u32 value);
extern void fn_8024DA9C(u32 stage, u32 color_operation, u32 alpha_operation,
                        u32 color_input, u32 alpha_input, u32 constant);
extern void fn_802504A4(void *object, u32 texture_map);
extern void fn_8024FA9C(u32 value);
extern void fn_8024FAE0(u32 slot, u32 value, u32 arg2, u32 arg3, u32 arg4,
                        u32 arg5, u32 mode);
extern void fn_80251778(u32 value);
extern void fn_802515A0(u32 stage, u32 coordinate, u32 texture_map,
                        u32 color_channel);
extern void fn_80251290(u32 id, GXColor color);
extern void fn_80251138(u32 index, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
extern void fn_802511C0(u32 index, u32 arg1, u32 arg2, u32 arg3, u32 arg4,
                        u32 arg5);
extern void fn_8024E478(u32 arg0, u32 arg1, u32 count);

volatile f32 GXWGFifo : 0xCC008000;

/* Copies the RGB channels of src to dst (alpha untouched), inverting them when
 * invert is set. The callers pass the same colour as src and dst; retail's
 * else path still re-stores g and b (the compiler drops only the r self-copy). */
static inline void CopyColorRGB(GXColor *dst, const GXColor *src, int invert) {
    if (invert) {
        dst->r = 255 - src->r;
        dst->g = 255 - src->g;
        dst->b = 255 - src->b;
    } else {
        dst->r = src->r;
        dst->g = src->g;
        dst->b = src->b;
    }
}

void screen_filter_draw_one_copy(void) {
    GXColor color;
    f32 scale;

    view_load_screen_projection();
    fn_8024D25C();
    fn_8024CD94(9, 1);
    fn_8024CD94(13, 1);
    fn_8024DD6C(1);
    fn_8024DA9C(0, 1, 4, 60, 0, 125);
    fn_802504A4(screen_filter_first_texture, 2);
    fn_8024FA9C(0);
    fn_8024FAE0(4, 0, 0, 0, 0, 2, 2);
    fn_8024FAE0(5, 0, 0, 0, 0, 2, 2);
    fn_80251778(2);
    fn_802515A0(0, 0, 3, 255);
    fn_802515A0(1, 0, 2, 255);
    fn_80251290(1, screen_filter_tev_colour);

    color = screen_filter_tint;
    CopyColorRGB(&color, &color, screen_filter_inverted);
    fn_80251290(2, color);
    fn_80251138(0, 2, 8, 4, 15);
    fn_802511C0(0, 8, 0, 0, 1, 0);
    if (screen_filter_inverted != 0) {
        fn_80251138(1, 8, 15, 0, 15);
    } else {
        fn_80251138(1, 8, 15, 15, 0);
    }
    fn_802511C0(1, 0, 0, 0, 1, 0);
    fn_8024E478(0x80, 0, 4);
    GXWGFifo = 0.0f;
    GXWGFifo = 0.0f;
    GXWGFifo = 0.0f;
    GXWGFifo = 0.0f;
    GXWGFifo = 0.0f;
    scale = projection_state[10];
    GXWGFifo = scale;
    GXWGFifo = 0.0f;
    GXWGFifo = 0.0f;
    GXWGFifo = 1.0f;
    GXWGFifo = 0.0f;
    GXWGFifo = scale;
    scale = projection_state[11];
    GXWGFifo = scale;
    GXWGFifo = 0.0f;
    GXWGFifo = 1.0f;
    GXWGFifo = 1.0f;
    GXWGFifo = 0.0f;
    GXWGFifo = scale;
    GXWGFifo = 0.0f;
    GXWGFifo = 0.0f;
    GXWGFifo = 1.0f;
}
