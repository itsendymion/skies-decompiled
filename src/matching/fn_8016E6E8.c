typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct LabelNodeDrawTwoLineEntryObject {
    u8 pad_00[0x2C];
    f32 x_2C;
    f32 y_30;
    u8 pad_34[0x40];
    f32 scale_74;
    u8 pad_78[0x44];
    struct LabelNodeDrawTwoLineEntryEntry *entry_BC;
} LabelNodeDrawTwoLineEntryObject;

typedef struct LabelNodeDrawTwoLineEntryEntry {
    const char *name_00;
    s32 value_04;
    const char *name_08;
    s32 value_0C;
    u8 pad_10[4];
    s8 locked_14;
} LabelNodeDrawTwoLineEntryEntry;

typedef struct LabelNodeDrawTwoLineEntryContext {
    u8 pad_00[4];
    s32 selected_04;
} LabelNodeDrawTwoLineEntryContext;

typedef struct LabelNodeDrawTwoLineEntryGlobal {
    u8 pad_00[0x24];
    LabelNodeDrawTwoLineEntryContext **context_24;
} LabelNodeDrawTwoLineEntryGlobal;

extern LabelNodeDrawTwoLineEntryGlobal *field_menu_root;
extern const f32 lbl_8034ACA0;
extern const f32 lbl_8034ACB8;
__declspec(section ".sdata2") extern const char label_node_draw_two_line_entry_number_format[];

extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 color);
extern void text_colour_stack_pop(s32 amount);
extern void text_queue_at_position(s16 x, s16 y, const char *text);
extern void text_add_debug_line(s16 x, s16 y, const char *format, ...);
extern s32 moonberry_screen_next_special_art(void);
extern s32 field_menu_selected_member_query_byte(void);

void label_node_draw_two_line_entry(LabelNodeDrawTwoLineEntryObject *self)
{
    s32 left;
    s32 x;
    s32 y;
    LabelNodeDrawTwoLineEntryEntry *entry;
    LabelNodeDrawTwoLineEntryContext *context;
    f32 saved;
    s32 top;
    s32 right;
    x = (s32)self->x_2C;
    y = (s32)self->y_30;
    entry = self->entry_BC;
    context = *field_menu_root->context_24;

    saved = text_style_get_depth();
    text_style_set_depth(lbl_8034ACB8 + (lbl_8034ACA0 + self->scale_74));
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);

    left = x + 0x18;
    top = y + 6;
    right = x + 0x110;

    text_queue_at_position((s16)left, (s16)top, entry->name_00);
    text_add_debug_line((s16)right, (s16)top, label_node_draw_two_line_entry_number_format, entry->value_04);

    if (entry->locked_14 == 0 && context->selected_04 == moonberry_screen_next_special_art()) {
        entry->value_0C = field_menu_selected_member_query_byte();
        text_queue_at_position((s16)left, (s16)(top + 0x18), entry->name_08);
        text_add_debug_line((s16)right, (s16)(top + 0x18), label_node_draw_two_line_entry_number_format, entry->value_0C);
    }

    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
