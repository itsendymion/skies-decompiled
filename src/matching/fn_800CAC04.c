typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct NumberPopupDrawContext {
    u32 header_00[7];
    u32 mode_1C;
    u32 operation_20;
    u32 other_24;
} NumberPopupDrawContext;

extern const f32 map_glyph_texture_u[11];
extern const f32 map_glyph_texture_v[11];

extern s32 decimal_digit_count(s32 value);
extern s32 decimal_digit_at(s32 value, s32 digits);
extern void draw_context_init_default(NumberPopupDrawContext *context);
extern void draw_context_push(NumberPopupDrawContext *context);
extern void draw_context_pop(s32 mode);
extern void textured_rect_draw_2d(void *resource, u32 color, f32 x, f32 y, f32 depth, f32 width, f32 height,
                        f32 u, f32 v, f32 du, f32 dv);

static inline void draw_glyph(void *resource, u32 color, f32 x, f32 y, f32 depth, s32 glyph, f32 size)
{
    switch (glyph) {
    case 11:
        textured_rect_draw_2d(resource, color, x, y, depth, 48.0f * size, 24.0f * size,
                    0.25f, 0.625f, 0.75f, 0.3671875f);
        break;
    default:
        textured_rect_draw_2d(resource, color, x, y, depth, 12.0f * size, 16.0f * size,
                    map_glyph_texture_u[glyph], map_glyph_texture_v[glyph], 0.1875f, 0.25f);
        break;
    }
}

void number_popup_draw(void *resource, u32 alpha, s32 value, u32 shadow_alpha, f32 y, f32 scale, f32 step)
{
    NumberPopupDrawContext context;
    f32 x;
    f32 start_x;
    u32 color;
    s32 digits;
    s32 remaining;
    s32 count;

    digits = decimal_digit_count(value);
    x = 320.0f - 43.0f * scale;
    draw_context_init_default(&context);
    draw_context_push(&context);
    color = (alpha << 24) | 0x00FFFFFF;
    y -= 40.0f * scale;
    draw_glyph(resource, color, x, y, 0.42918456f, 11, scale);
    x += 49.0f * scale;
    y += 8.0f * scale;
    draw_glyph(resource, color, x, y, 0.42918456f, 10, scale);
    x += 13.0f * scale;
    start_x = x;
    y -= 8.0f * (step - 1.5f);
    for (count = digits; count > 0; count--) {
        draw_glyph(resource, color, x, y, 0.42918456f, decimal_digit_at(value, count), step);
        x += 12.0f * step;
    }
    draw_context_pop(0);
    if (shadow_alpha != 0) {
        x = start_x;
        draw_context_init_default(&context);
        context.mode_1C = 8;
        context.operation_20 = 10;
        draw_context_push(&context);
        color = (shadow_alpha << 24) | 0x00FFFFFF;
        for (remaining = digits; remaining > 0; remaining--) {
            draw_glyph(resource, color, x, y, 0.43918455f, decimal_digit_at(value, remaining), step);
            x += 12.0f * step;
        }
        draw_context_pop(0);
    }
}
