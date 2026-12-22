typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

extern f32 lbl_8034AD88;
extern void *menu_page_headings[];

extern f32 text_style_get_depth(void);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 arg0);
extern void text_style_set_depth(f32 arg0);
extern void text_colour_stack_pop(s32 arg0);
extern void text_queue_at_position(s16 arg0, s16 arg1, void *arg2);

void party_panel_draw_mode_label(u8 *arg0)
{
    s16 x = (s16)*(f32 *)(arg0 + 0x2C);
    s16 y = (s16)*(f32 *)(arg0 + 0x30);
    u8 *sub = *(u8 **)(arg0 + 0xBC);
    f32 saved = text_style_get_depth();
    s8 mode;
    void *text;
    s32 x_offset;
    s32 y_offset;

    text_colour_stack_push();
    text_style_set_colour(0xFF201008);
    text_style_set_depth(lbl_8034AD88 + *(f32 *)(arg0 + 0x74));

    mode = *(s8 *)(sub + 1);
    text = menu_page_headings[(s32)mode];
    if (mode == 0x0E || mode == 0x0F) {
        x_offset = 0x5A;
        y_offset = 0x11;
    } else if (mode == 0x12) {
        x_offset = 0x6C;
        y_offset = 0x11;
    } else {
        x_offset = 0x74;
        y_offset = 0x11;
    }

    text_queue_at_position((s16)(x + x_offset), (s16)(y + y_offset), text);
    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
