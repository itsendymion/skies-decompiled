typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef union {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

typedef struct VaList {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} VaList[1];

#define va_start(arguments, format) \
    ((void)format, __builtin_va_info(&arguments))

typedef struct RenderState {
    u8 pad_00[0x18];
    u16 field_18;
    u16 field_1A;
    u8 pad_1C[0x22 - 0x1C];
    u16 field_22;
    u16 field_24;
    u16 field_26;
    u16 field_28;
    u8 pad_2A[0x48 - 0x2A];
    s32 field_48;
} RenderState;

volatile PPCWGPipe GXWGFifo : 0xCC008000;

extern RenderState render_state_current;
extern u8 debug_text_glyph_sheet[];
extern u16 debug_text_saved_filter;
extern u16 debug_text_saved_blend_type;
extern u16 debug_text_saved_source_factor;
extern u16 debug_text_saved_destination_factor;
extern u16 debug_text_saved_blend;
extern f32 debug_text_glyph_size;
extern u32 debug_text_colour;
extern f32 text_draw_depth;

extern int fn_8025CC04(char *string, const char *format, void *arguments);
extern s32 strlen(const char *text);
extern void render_set_texture_filter(u16 value);
extern void render_set_blend_mode(u16 first, u16 second, u16 third, u16 fourth);
extern void view_load_screen_projection(void);
extern void primitive_apply_pipeline_preset(s32 preset, s32 enabled);
extern void render_texture_init_gx_object(void *arg0, int arg1);
extern void fn_8024E478(u8 type, u8 format, u16 count);

static inline void GXPosition3f32(f32 x, f32 y, f32 z)
{
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXColor1u32(u32 color)
{
    GXWGFifo.u32 = color;
}

static inline void GXTexCoord2f32(f32 s, f32 t)
{
    GXWGFifo.f32 = s;
    GXWGFifo.f32 = t;
}

/* Draws text as textured quads from a 16x16 glyph sheet (glyph code low nibble =
 * column, high nibble = row). position packs the signed 16-bit x (high half) and
 * y (low half) in glyph units; debug_text_glyph_size is the glyph size in pixels and
 * debug_text_colour the vertex colour. The blend/mode state is saved first and
 * restored afterwards. */
static inline void draw_text(s32 position, const char *text)
{
    const char *p;
    s16 length;
    s16 i;
    s16 x;
    s16 y;

    debug_text_saved_filter = render_state_current.field_18;
    debug_text_saved_blend_type = render_state_current.field_22;
    debug_text_saved_source_factor = render_state_current.field_24;
    debug_text_saved_destination_factor = render_state_current.field_26;
    debug_text_saved_blend = render_state_current.field_28;
    render_set_texture_filter(0);
    render_set_blend_mode(1, 4, 5, 5);
    render_state_current.field_1A = 0;
    view_load_screen_projection();
    primitive_apply_pipeline_preset(0, 1);
    render_state_current.field_48 = -1;
    render_texture_init_gx_object(debug_text_glyph_sheet, 0);
    x = (f32)(s16)(position >> 16) * debug_text_glyph_size;
    y = (f32)(s16)(position & 0xFFFF) * debug_text_glyph_size;
    length = strlen(text);
    for (i = 0, p = text; i < length; i++, p++) {
        signed char c;
        f32 u0;
        f32 v0;
        f32 u1;
        f32 v1;
        c = *p;
        u0 = 0.0625f * (f32)(c & 0xF);
        v0 = 0.0625f * (f32)(s16)((c >> 4) & 0xF);
        u1 = 0.0625f + u0;
        v1 = 0.0625f + v0;

        fn_8024E478(0x98, 0, 4);
        {
            f32 z = text_draw_depth;
            u32 color = debug_text_colour;
            f32 size;

            GXPosition3f32(x, y, z);
            GXColor1u32(color);
            GXTexCoord2f32(u0, v0);
            size = debug_text_glyph_size;
            GXPosition3f32(x, y + size, z);
            GXColor1u32(color);
            GXTexCoord2f32(u0, v1);
            GXPosition3f32(x + size, y, z);
            GXColor1u32(color);
            GXTexCoord2f32(u1, v0);
            GXPosition3f32(x + size, y + size, z);
            GXColor1u32(color);
            GXTexCoord2f32(u1, v1);
            x += (s16)size;
        }
    }
    render_set_blend_mode(debug_text_saved_blend_type, debug_text_saved_source_factor, debug_text_saved_destination_factor, debug_text_saved_blend);
    render_set_texture_filter(debug_text_saved_filter);
}

/* printf-style wrapper: formats into a 128-byte buffer and draws it. */
void debug_text_print_formatted(s32 position, const char *format, ...)
{
    char text[128];
    VaList arguments;

    va_start(arguments, format);
    fn_8025CC04(text, format, arguments);
    draw_text(position, text);
}
