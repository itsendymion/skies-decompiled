typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct GXColor { u8 r; u8 g; u8 b; u8 a; } GXColor;

extern int screen_filter_inverted;
extern GXColor screen_filter_channel_colour;
extern GXColor screen_filter_material_colour;
extern GXColor screen_filter_tev_colour;
extern u32 screen_filter_first_texture[];
extern GXColor screen_filter_tint;
extern f32 projection_state[];


extern void fn_80251A58(u32, u32, u32, u32);
extern void view_load_screen_projection(void);
extern void fn_8024D25C(void);
extern void fn_8024CD94(u32, u32);
extern void fn_802504A4(void *, u32);
extern void fn_8024FAE0(u32, u32, u32, u32, u32, u32, u32);
extern void fn_8024F8B4(u32, GXColor);
extern void fn_8024F9A8(u32, GXColor);
extern void fn_8024FA9C(u32);
extern void fn_8024DD6C(u32);
extern void fn_80251778(u32);
extern void fn_802515A0(u32, u32, u32, u32);
extern void fn_80251138(u32, u32, u32, u32, u32);
extern void fn_802511C0(u32, u32, u32, u32, u32, u32);
extern void fn_8025117C(u32, u32, u32, u32, u32);
extern void fn_80251228(u32, u32, u32, u32, u32, u32);
extern void fn_80251430(u32, u32, u32, u32, u32);
extern void fn_802513DC(u32, u32, u32);
extern void fn_80251B04(u32, u32, u32);
extern void fn_8024E6DC(u32);
extern void fn_8024DA9C(u32, u32, u32, u32, u32, u32);
extern void fn_80251290(u32, GXColor);
extern void fn_8024E478(u8, u8, u32);

volatile f32 GXWGFifo : 0xCC008000;


/* Material and ambient colour of channel 4 (GX_COLOR0A0) set together. */
static inline void SetChannelColor(GXColor color)
{
    fn_8024F8B4(4, color);
    fn_8024F9A8(4, color);
}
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

void screen_filter_draw_two_copies(void) {
    GXColor tint;
    GXColor register_color;
    GXColor material;
    f32 dimension;


    fn_80251A58(2, 1, 1, 1);
    material = screen_filter_material_colour;
    view_load_screen_projection();
    fn_8024D25C();
    fn_8024CD94(9, 1);
    fn_8024FAE0(4, 0, 0, 0, 0, 2, 2);
    fn_8024FAE0(5, 0, 0, 0, 0, 2, 2);
    SetChannelColor(material);
    fn_8024FA9C(1);
    fn_8024DD6C(0);
    fn_80251778(1);
    fn_802515A0(0, 255, 255, 4);
    fn_80251138(0, 15, 15, 15, 10);
    fn_802511C0(0, 0, 0, 0, 1, 0);
    fn_8025117C(0, 7, 7, 7, 5);
    fn_80251228(0, 0, 0, 0, 1, 0);
    fn_8024E6DC(0);
    fn_8024E478(0x80, 0, 4);
    GXWGFifo = 0.0f; GXWGFifo = 0.0f; GXWGFifo = 0.0f;
    dimension = projection_state[10];
    GXWGFifo = dimension; GXWGFifo = 0.0f; GXWGFifo = 0.0f;
    GXWGFifo = dimension; GXWGFifo = projection_state[11]; GXWGFifo = 0.0f;
    GXWGFifo = 0.0f; GXWGFifo = dimension; GXWGFifo = 0.0f;

    view_load_screen_projection();
    fn_802504A4(screen_filter_first_texture, 2);
    fn_8024FA9C(1);
    fn_8024FAE0(4, 0, 0, 0, 0, 2, 2);
    fn_8024FAE0(5, 0, 0, 0, 0, 2, 2);
    fn_8024F8B4(4, screen_filter_channel_colour);
    fn_8024F9A8(4, screen_filter_channel_colour);
    fn_8024DD6C(1);
    fn_8024DA9C(0, 1, 4, 60, 0, 125);
    fn_80251778(1);
    fn_802515A0(0, 0, 2, 4);
    fn_80251138(0, 15, 8, 10, 15);
    fn_802511C0(0, 0, 0, 0, 1, 0);
    fn_8025117C(0, 7, 4, 5, 7);
    fn_80251228(0, 0, 0, 0, 1, 0);
    fn_80251430(0, 0, 1, 2, 3);
    fn_802513DC(0, 0, 0);
    fn_80251B04(0, 7, 0);
    fn_80251A58(2, 1, 1, 7);
    fn_8024D25C();
    fn_8024CD94(9, 1);
    fn_8024CD94(13, 1);
    fn_8024E6DC(0);
    fn_8024E478(0x80, 0, 4);
    GXWGFifo = 0.0f; GXWGFifo = 0.0f; GXWGFifo = 0.0f; GXWGFifo = 0.0f; GXWGFifo = 0.0f;
    dimension = projection_state[10];
    GXWGFifo = dimension; GXWGFifo = 0.0f; GXWGFifo = 0.0f; GXWGFifo = 1.0f; GXWGFifo = 0.0f;
    GXWGFifo = dimension;
    dimension = projection_state[11];
    GXWGFifo = dimension; GXWGFifo = 0.0f; GXWGFifo = 1.0f; GXWGFifo = 1.0f;
    GXWGFifo = 0.0f; GXWGFifo = dimension; GXWGFifo = 0.0f; GXWGFifo = 0.0f; GXWGFifo = 1.0f;

    fn_8024FA9C(1);
    fn_80251778(1);
    fn_802515A0(0, 0, 3, 4);
    register_color = screen_filter_tev_colour;
    fn_80251290(1, register_color);
    /* Optionally inverted RGB of the fade tint; alpha is kept. */
    tint = screen_filter_tint;
    CopyColorRGB(&tint, &tint, screen_filter_inverted);
    fn_80251290(2, tint);
    fn_80251138(0, 2, 8, 4, 15);
    fn_802511C0(0, 8, 0, 0, 1, 0);
    if (screen_filter_inverted != 0) {
        fn_80251A58(1, 0, 3, 0);
    } else {
        fn_80251A58(1, 1, 1, 0);
    }
    fn_8024E478(0x80, 0, 4);
    GXWGFifo = 0.0f; GXWGFifo = 0.0f; GXWGFifo = 0.0f; GXWGFifo = 0.0f; GXWGFifo = 0.0f;
    dimension = projection_state[10];
    GXWGFifo = dimension; GXWGFifo = 0.0f; GXWGFifo = 0.0f; GXWGFifo = 1.0f; GXWGFifo = 0.0f;
    GXWGFifo = dimension;
    dimension = projection_state[11];
    GXWGFifo = dimension; GXWGFifo = 0.0f; GXWGFifo = 1.0f; GXWGFifo = 1.0f;
    GXWGFifo = 0.0f; GXWGFifo = dimension; GXWGFifo = 0.0f; GXWGFifo = 0.0f; GXWGFifo = 1.0f;
}
