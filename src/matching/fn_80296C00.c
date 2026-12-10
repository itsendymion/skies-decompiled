typedef unsigned char u8;
typedef unsigned int u32;

typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;

extern GXColor clear_colour;

extern void fn_8024EEE8(GXColor clear_color, u32 clear_depth);

/* Unpacks a 0xAARRGGBB word into the shared clear colour and applies it with
 * the maximum 24-bit depth. Callers pass two further words that retail ignores. */
void render_set_clear_colour(u32 color, int unused0, int unused1)
{
    u32 alpha = color >> 24;
    u32 original_color = color;

    color = (color >> 16) & 0xFF;
    clear_colour.r = color;
    clear_colour.a = alpha;
    clear_colour.g = original_color >> 8;
    clear_colour.b = original_color;
    fn_8024EEE8(clear_colour, 0x00FFFFFF);
}
