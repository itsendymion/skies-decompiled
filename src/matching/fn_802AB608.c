typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef struct Color { u8 r,g,b,a; } Color;
extern Color screen_filter_clear_colour;
extern float projection_state[12];
extern s32 screen_filter_copy_format;
extern void *screen_filter_first_buffer;
extern void fn_80251B38(u8);
extern void fn_802514C8(u32,u8,u32,u32,u8);
extern void fn_80251B04(u8,u32,u8);
extern void fn_8024EEE8(Color,u32);
extern void fn_8024E938(u16,u16,u16,u16);
extern void fn_8024EA04(u16,u16,u32,u8);
extern void fn_8025117C(u32,u32,u32,u32,u32);
extern void fn_8024F2F0(void *,u8);
extern void fn_80251A58(u32,u32,u32,u32);
extern void view_load_screen_projection(void);
extern void fn_8024D25C(void);
extern void fn_8024CD94(u32,u32);
extern void fn_8024FAE0(u32,u8,u32,u32,u32,u32,u32);
extern void fn_8024F8B4(u32,Color);
extern void fn_8024F9A8(u32,Color);
extern void fn_8024FA9C(u8);
extern void fn_8024DD6C(u8);
extern void fn_80251778(u8);
extern void fn_802515A0(u32,u32,u32,u32);
extern void fn_80251138(u32,u32,u32,u32,u32);
extern void fn_802511C0(u32,u32,u32,u32,u8,u32);
extern void fn_80251228(u32,u32,u32,u32,u8,u32);
extern void fn_8024E6DC(u32);
extern void fn_8024E478(u8,u8,u16);
volatile float GXWGFifo : 0xCC008000;

/* Draw a flat-coloured quad over the viewport extent (projection_state[10], [11]). */
static inline void draw_clear_quad(Color color)
{
    float width;
    view_load_screen_projection();
    fn_8024D25C();
    fn_8024CD94(9,1);
    fn_8024FAE0(4,0,0,0,0,2,2);
    fn_8024FAE0(5,0,0,0,0,2,2);
    fn_8024F8B4(4,color);
    fn_8024F9A8(4,color);
    fn_8024FA9C(1);
    fn_8024DD6C(0);
    fn_80251778(1);
    fn_802515A0(0,255,255,4);
    fn_80251138(0,15,15,15,10);
    fn_802511C0(0,0,0,0,1,0);
    fn_8025117C(0,7,7,7,5);
    fn_80251228(0,0,0,0,1,0);
    fn_8024E6DC(0);
    fn_8024E478(0x80,0,4);
    /* Four screen-space quad corners (x, y, z) written straight to the GX FIFO. */
    GXWGFifo = 0.0f;
    GXWGFifo = 0.0f;
    GXWGFifo = 0.0f;
    width = projection_state[10];
    GXWGFifo = width;
    GXWGFifo = 0.0f;
    GXWGFifo = 0.0f;
    GXWGFifo = width;
    GXWGFifo = projection_state[11];
    GXWGFifo = 0.0f;
    GXWGFifo = 0.0f;
    GXWGFifo = width; /* Retail uses the width, not the height, for the last corner's y. */
    GXWGFifo = 0.0f;
}

void screen_filter_clear_and_copy(void)
{
    u16 width;
    u16 height;

    fn_80251B38(1);
    fn_802514C8(7,0,0,7,0);
    fn_80251B04(0,0,0);
    fn_8024EEE8(screen_filter_clear_colour,0xFFFFFF);
    width = projection_state[10];
    height = projection_state[11];
    fn_8024E938(0, 0, width, height);
    if (screen_filter_copy_format == 1) {
        fn_8024EA04(projection_state[10],projection_state[11],0x28,0);
        fn_8025117C(0,6,7,7,7);
        fn_8024F2F0(screen_filter_first_buffer,0);
        fn_80251B04(1,7,0);
        fn_80251A58(2,1,1,7);
        draw_clear_quad(screen_filter_clear_colour);
    } else {
        fn_8024EA04(projection_state[10],projection_state[11],screen_filter_copy_format,0);
        fn_8024F2F0(screen_filter_first_buffer,1);
    }
    fn_80251B04(1,3,0);
}
