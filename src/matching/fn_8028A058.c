typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct GXColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} GXColor;

/* Cached material colour of the line-drawing state. */
extern GXColor primitive_line_colour;

void primitive_apply_pipeline_preset(int preset, int enabled);
void fn_8024F9A8(int channel, GXColor color); /* GXSetChanMatColor */
void fn_8024E5F0(int width, int tex_offsets); /* GXSetLineWidth */

/*
 * Line-drawing state setup: applies render preset 5 with the caller's enabled flag, unpacks the
 * 0xAARRGGBB colour into the cached GXColor and sets it as the GX_COLOR0A0 material colour, then
 * sets the GX line width (1/6-pixel units) to 12 * (0.16 + width) with no texture offset.
 */
void primitive_setup_lines(u32 color, int enabled, f32 width)
{
    primitive_apply_pipeline_preset(5, enabled);

    primitive_line_colour.a = color >> 24;
    primitive_line_colour.r = color >> 16;
    primitive_line_colour.g = color >> 8;
    primitive_line_colour.b = color;
    fn_8024F9A8(4, primitive_line_colour);

    fn_8024E5F0((int)(12.0f * (0.16f + width)), 0);
}
