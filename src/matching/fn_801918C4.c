typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct ShipStatusDrawLinePayload {
    char pad_00[0x2C];
    f32 x_2C;
    f32 y_30;
    char pad_34[0x40];
    f32 offset_74;
} ShipStatusDrawLinePayload;

extern u8 menu_screen_table[];
extern const f32 lbl_8034B444;
__declspec(section ".sdata2") extern const char ship_status_draw_line_number_format1[];
__declspec(section ".sdata2") extern const char ship_status_draw_line_number_format2[];
__declspec(section ".sdata2") extern const char ship_status_draw_line_number_format3[];

extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 value);
extern void text_colour_stack_pop(s32 value);
extern void text_queue_at_position(s16 x, s16 y, const char *text);
extern void text_add_debug_line(s16 x, s16 y, const char *format, ...);
extern void *field_menu_ship_max_hp(void);

void ship_status_draw_line(ShipStatusDrawLinePayload *arg0)
{
    s16 x = (s16)arg0->x_2C;
    s16 y = (s16)arg0->y_30;
    u8 *context = *(u8 **)(menu_screen_table + 4);
    f32 saved = text_style_get_depth();

    text_style_set_depth(lbl_8034B444 + arg0->offset_74);
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);

    text_queue_at_position((s16)(x + 0x56), (s16)(y + 6), (const char *)(context + 2));
    text_add_debug_line((s16)(x + 0x56), (s16)(y + 0x1E), ship_status_draw_line_number_format1);
    text_add_debug_line((s16)(x + 0x6E), (s16)(y + 0x1E), ship_status_draw_line_number_format2,
                *(s32 *)(context + 0x14));
    text_add_debug_line((s16)(x + 0xB6), (s16)(y + 0x1E), ship_status_draw_line_number_format3);
    /* Ship maximum HP: field_menu_ship_max_hp is defined void but leaves
       ship_stats_maximum_hp's result in r3. */
    text_add_debug_line((s16)(x + 0xC2), (s16)(y + 0x1E), ship_status_draw_line_number_format2, field_menu_ship_max_hp());

    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
