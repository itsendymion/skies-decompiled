typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct OptionRowDrawSub {
    s32 index;
} OptionRowDrawSub;

typedef struct OptionRowDrawPayload {
    s32 mode;
    char pad04[0x28];
    f32 x2C;
    f32 y30;
    char pad34[0x40];
    f32 field74;
    char pad78[0x44];
    OptionRowDrawSub *subBC;
} OptionRowDrawPayload;

typedef struct OptionRowDrawEntry {
    char pad00[0x04];
    void *field04;
    void *field08;
    void *field0C;
    char pad10[0x04];
} OptionRowDrawEntry;

extern OptionRowDrawEntry settings_options[];
extern f32 lbl_8034B398;

extern void text_queue_at_position(s16 arg0, s16 arg1, void *arg2);
extern void text_style_set_depth(f32 arg0);
extern f32 text_style_get_depth(void);
extern void text_style_set_colour(s32 arg0);
extern void text_colour_stack_pop(s32 arg0);
extern void text_colour_stack_push(void);
extern s32 field_menu_option_display_byte(s8 arg0);

void option_row_draw(OptionRowDrawPayload *arg0) {
    OptionRowDrawPayload *payload = arg0;
    s16 y;
    s16 x;
    OptionRowDrawSub *sub = payload->subBC;
    f32 saved;
    x = (s16)payload->x2C;
    y = (s16)payload->y30;
    saved = text_style_get_depth();

    text_style_set_depth(lbl_8034B398 + payload->field74);
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);

    text_queue_at_position((s16)(x + 0x12), (s16)(y + 0x11), settings_options[sub->index].field04);

    switch ((s16)field_menu_option_display_byte((s8)sub->index)) {
    case 0:
        text_colour_stack_push();
        text_style_set_colour(0x40201008);
        text_queue_at_position((s16)(x + 0x102), (s16)(y + 0x11), settings_options[sub->index].field0C);
        text_colour_stack_pop(1);
        text_queue_at_position((s16)(x + 0x92), (s16)(y + 0x11), settings_options[sub->index].field08);
        break;
    case 1:
        text_colour_stack_push();
        text_style_set_colour(0x40201008);
        text_queue_at_position((s16)(x + 0x92), (s16)(y + 0x11), settings_options[sub->index].field08);
        text_colour_stack_pop(1);
        text_queue_at_position((s16)(x + 0x102), (s16)(y + 0x11), settings_options[sub->index].field0C);
        break;
    }

    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
