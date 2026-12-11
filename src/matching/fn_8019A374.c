typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct MenuDrawEightDigitNumberContext {
    u32 words[10];
} MenuDrawEightDigitNumberContext;

extern void draw_context_init_default(MenuDrawEightDigitNumberContext *context);
extern s32 draw_context_push(MenuDrawEightDigitNumberContext *context);
extern void draw_context_pop(s32 arg0);
extern void draw_context_reapply_full(void);
extern void menu_draw_digit_glyph(s32 unused, s32 digit, s8 column, u32 color, s8 style, f32 x, f32 y,
                        f32 depth);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(u32 color);
extern void text_colour_stack_pop(s32 amount);
extern void text_queue_at_position(s32 x, s32 y, const char *text);

/* Draws a signed eight-digit number right-aligned at (x, y) with leading-zero suppression. */
void menu_draw_eight_digit_number(s32 value, u32 color, s8 style, f32 x, f32 y, f32 z)
{
    s32 d6;
    s32 d5;
    s32 d4;
    s32 d3;
    s32 d2;
    s32 d1;
    s32 d0;
    s32 unused; /* never assigned; menu_draw_digit_glyph ignores its first argument */
    s8 first;
    s32 suppress;
    s32 n;
    s32 d7;
    f32 saved;
    MenuDrawEightDigitNumberContext context;

    draw_context_init_default(&context);
    draw_context_push(&context);
    suppress = 1;
    first = -1;
    n = value;
    if (value < 0) {
        n = -value;
    }
    /* Eight decimal places; the billions and hundred-millions are dropped. */
    d7 = n % 1000000000 % 100000000 / 10000000;
    d6 = n % 1000000000 % 100000000 % 10000000 / 1000000;
    d5 = n % 1000000000 % 100000000 % 10000000 % 1000000 / 100000;
    d4 = n % 1000000000 % 100000000 % 10000000 % 1000000 % 100000 / 10000;
    d3 = n % 1000000000 % 100000000 % 10000000 % 1000000 % 100000 % 10000 / 1000;
    d2 = n % 1000000000 % 100000000 % 10000000 % 1000000 % 100000 % 10000 % 1000 / 100;
    d1 = n % 1000000000 % 100000000 % 10000000 % 1000000 % 100000 % 10000 % 1000 % 100 / 10;
    d0 = n % 1000000000 % 100000000 % 10000000 % 1000000 % 100000 % 10000 % 1000 % 100 % 10;
    if (d7 > 0) {
        suppress = 0;
        menu_draw_digit_glyph(unused, d7, 7, color, style, x, y, z);
        if (first == -1) {
            first = 7;
        }
    } else if (suppress != 1) {
        menu_draw_digit_glyph(unused, d7, 7, color, style, x, y, z);
        if (first == -1) {
            first = 7;
        }
    }
    if (d6 > 0) {
        suppress = 0;
        menu_draw_digit_glyph(unused, d6, 6, color, style, x, y, z);
        if (first == -1) {
            first = 6;
        }
    } else if (suppress != 1) {
        menu_draw_digit_glyph(unused, d6, 6, color, style, x, y, z);
        if (first == -1) {
            first = 6;
        }
    }
    if (d5 > 0) {
        suppress = 0;
        menu_draw_digit_glyph(unused, d5, 5, color, style, x, y, z);
        if (first == -1) {
            first = 5;
        }
    } else if (suppress != 1) {
        menu_draw_digit_glyph(unused, d5, 5, color, style, x, y, z);
        if (first == -1) {
            first = 5;
        }
    }
    if (d4 > 0) {
        suppress = 0;
        menu_draw_digit_glyph(unused, d4, 4, color, style, x, y, z);
        if (first == -1) {
            first = 4;
        }
    } else if (suppress != 1) {
        menu_draw_digit_glyph(unused, d4, 4, color, style, x, y, z);
        if (first == -1) {
            first = 4;
        }
    }
    if (d3 > 0) {
        suppress = 0;
        menu_draw_digit_glyph(unused, d3, 3, color, style, x, y, z);
        if (first == -1) {
            first = 3;
        }
    } else if (suppress != 1) {
        menu_draw_digit_glyph(unused, d3, 3, color, style, x, y, z);
        if (first == -1) {
            first = 3;
        }
    }
    if (d2 > 0) {
        suppress = 0;
        menu_draw_digit_glyph(unused, d2, 2, color, style, x, y, z);
        if (first == -1) {
            first = 2;
        }
    } else if (suppress != 1) {
        menu_draw_digit_glyph(unused, d2, 2, color, style, x, y, z);
        if (first == -1) {
            first = 2;
        }
    }
    if (d1 > 0) {
        suppress = 0;
        menu_draw_digit_glyph(unused, d1, 1, color, style, x, y, z);
        if (first == -1) {
            first = 1;
        }
    } else if (suppress != 1) {
        menu_draw_digit_glyph(unused, d1, 1, color, style, x, y, z);
        if (first == -1) {
            first = 1;
        }
    }
    menu_draw_digit_glyph(unused, d0, 0, color, style, x, y, z);
    if (first == -1) {
        first = 0;
    }
    if (value < 0) {
        saved = text_style_get_depth();
        text_style_set_depth(z);
        text_colour_stack_push();
        text_style_set_colour(color);
        switch (style) {
        case 0:
            text_queue_at_position((s32)(x + (f32)((s8)(first + 1) * -12)), (s32)(y - 4.0f), "-");
            break;
        case 1:
            text_queue_at_position((s32)(2.0f + (x + (f32)((s8)(first + 1) * -14))), (s32)(y - 4.0f), "-");
            break;
        }
        text_colour_stack_pop(1);
        text_style_set_depth(saved);
    }
    draw_context_pop(0);
    draw_context_reapply_full();
}
