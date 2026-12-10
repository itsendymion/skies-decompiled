typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct DigitModel {
    u8 pad_00[0x14];
    u32 color_14;
} DigitModel;

/* Digit sprite returned by ship_menu_digit_resource (resource 0x15 + digit). */
typedef struct DigitSprite {
    u8 pad_00[4];
    DigitModel *model_04;
    u8 pad_08[0x0C];
    f32 x_14;
    f32 y_18;
} DigitSprite;

/* Caller-filled request (ship_menu_panel_draw_numbers builds one on its stack). */
typedef struct NumberDisplay {
    s16 x_00;
    s16 y_02;
    s32 value_04;
    f32 field_08;
    f32 field_0C;
    u32 color_10;
} NumberDisplay;

/* Argument block of ship_draw_sprite_group_context_f4. */
typedef struct SpriteDraw {
    DigitSprite *sprite_00;
    f32 field_04;
    f32 field_08;
    u32 flags_0C;
    u32 mode_10;
    f32 field_14;
    f32 field_18;
} SpriteDraw;


extern DigitSprite *ship_menu_digit_resource(s8 digit);
extern void ship_draw_sprite_group_context_f4(SpriteDraw *draw);

/* Draws one digit sprite at (x, y) tinted with color, then restores the sprite's own color. */
static inline void DrawDigit(s8 digit, s32 x, s32 y, f32 field_04, f32 field_18, u32 color)
{
    SpriteDraw draw;
    u32 saved_color;

    draw.sprite_00 = ship_menu_digit_resource(digit);
    saved_color = draw.sprite_00->model_04->color_14;
    draw.sprite_00->x_14 = x;
    draw.sprite_00->y_18 = y;
    draw.sprite_00->model_04->color_14 = color;
    draw.field_04 = field_04;
    draw.field_08 = 0.0f;
    draw.flags_0C = 0;
    draw.mode_10 = 0;
    draw.field_14 = 1.0f;
    draw.field_18 = field_18;
    ship_draw_sprite_group_context_f4(&draw);
    draw.sprite_00->model_04->color_14 = saved_color;
}

/*
 * Draws display->value as up to eight decimal digits, right-aligned: digit k
 * (k = 0 for the ones) is placed at x - spacing * k. Leading zeros are
 * suppressed; the ones digit is always drawn.
 */
void ship_draw_right_aligned_number(NumberDisplay *display, s32 spacing)
{
    s32 value;
    s16 x;
    s16 y;
    f32 field_08;
    f32 field_0C;
    u32 color;
    s16 d7;
    s16 d6;
    s16 d5;
    s16 d4;
    s16 d3;
    s16 d2;
    s16 d1;
    s16 d0;
    s32 leading;

    value = display->value_04;
    d7 = value / 10000000;
    d6 = (value - d7 * 10000000) / 1000000;
    d5 = (value - d7 * 10000000 - d6 * 1000000) / 100000;
    d4 = (value - d7 * 10000000 - d6 * 1000000 - d5 * 100000) / 10000;
    d3 = (value - d7 * 10000000 - d6 * 1000000 - d5 * 100000 - d4 * 10000) / 1000;
    d2 = (value - d7 * 10000000 - d6 * 1000000 - d5 * 100000 - d4 * 10000 - d3 * 1000) / 100;
    d1 = (value - d7 * 10000000 - d6 * 1000000 - d5 * 100000 - d4 * 10000 - d3 * 1000 - d2 * 100) / 10;
    d0 = value - d7 * 10000000 - d6 * 1000000 - d5 * 100000 - d4 * 10000 - d3 * 1000 - d2 * 100 - d1 * 10;
    x = display->x_00;
    y = display->y_02;
    field_08 = display->field_08;
    field_0C = display->field_0C;
    color = display->color_10;
    leading = 1;

    if (d7 > 0) {
        leading = 0;
        DrawDigit(d7, x - spacing * 7, y, field_08, field_0C, color);
    }
    if (d6 > 0) {
        leading = 0;
        DrawDigit(d6, x - spacing * 6, y, field_08, field_0C, color);
    } else if (leading != 1) {
        DrawDigit(d6, x - spacing * 6, y, field_08, field_0C, color);
    }
    if (d5 > 0) {
        leading = 0;
        DrawDigit(d5, x - spacing * 5, y, field_08, field_0C, color);
    } else if (leading != 1) {
        DrawDigit(d5, x - spacing * 5, y, field_08, field_0C, color);
    }
    if (d4 > 0) {
        leading = 0;
        DrawDigit(d4, x - spacing * 4, y, field_08, field_0C, color);
    } else if (leading != 1) {
        DrawDigit(d4, x - spacing * 4, y, field_08, field_0C, color);
    }
    if (d3 > 0) {
        leading = 0;
        DrawDigit(d3, x - spacing * 3, y, field_08, field_0C, color);
    } else if (leading != 1) {
        DrawDigit(d3, x - spacing * 3, y, field_08, field_0C, color);
    }
    if (d2 > 0) {
        leading = 0;
        DrawDigit(d2, x - spacing * 2, y, field_08, field_0C, color);
    } else if (leading != 1) {
        DrawDigit(d2, x - spacing * 2, y, field_08, field_0C, color);
    }
    if (d1 > 0) {
        leading = 0;
        DrawDigit(d1, x - spacing * 1, y, field_08, field_0C, color);
    } else if (leading != 1) {
        DrawDigit(d1, x - spacing * 1, y, field_08, field_0C, color);
    }
    DrawDigit(d0, x, y, field_08, field_0C, color);
}
