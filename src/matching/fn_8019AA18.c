typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct MenuDrawDigitGlyphMaterial {
    u8 pad_00[0x14];
    u32 color_14;
} MenuDrawDigitGlyphMaterial;

typedef struct MenuDrawDigitGlyphGlyph {
    u8 pad_00[4];
    MenuDrawDigitGlyphMaterial *material_04;
    u8 pad_08[0xC];
    f32 x_14;
    f32 y_18;
} MenuDrawDigitGlyphGlyph;

extern const f32 lbl_8034B484; /* 1.0f */
extern const f32 lbl_8034B4A0; /* 0.0f */

extern u32 sequence_panel_digit_group(s16 selection);
extern u32 sequence_panel_digit_group_second(s16 selection);
extern void sprite_group_emit_menu(void *arg0, u32 arg1, u32 arg2,
                        f32 value0, f32 value1, f32 value2, f32 value3);

/*
 * Draws one digit glyph at column `column` to the left of x. The first
 * parameter is never read: it is overwritten with the fetched glyph (callers
 * pass an unassigned value). Retail colours the glyph as that parameter's web
 * (a judgment call).
 */
void menu_draw_digit_glyph(MenuDrawDigitGlyphGlyph *glyph, s32 digit, s8 column, u32 color, s8 style,
                 f32 x, f32 y, f32 depth)
{
    u32 previous;

    switch (style) {
    case 0:
        glyph = (MenuDrawDigitGlyphGlyph *)sequence_panel_digit_group_second(digit);
        glyph->x_14 = x + (f32)(column * -12);
        break;
    case 1:
        glyph = (MenuDrawDigitGlyphGlyph *)sequence_panel_digit_group(digit);
        glyph->x_14 = x + (f32)(column * -14);
        break;
    default:
        glyph = (MenuDrawDigitGlyphGlyph *)sequence_panel_digit_group_second(digit);
        glyph->x_14 = x + (f32)(column * -12);
        break;
    }
    glyph->y_18 = y;
    previous = glyph->material_04->color_14;
    glyph->material_04->color_14 = color;
    sprite_group_emit_menu(glyph, 0, 0, depth, lbl_8034B4A0, lbl_8034B484, lbl_8034B484);
    glyph->material_04->color_14 = previous;
}
