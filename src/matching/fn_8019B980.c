typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct SequencePanelDrawCountersObject {
    unsigned char pad_00[0x2C];
    f32 x;
    f32 y;
    unsigned char pad_34[0x40];
    f32 scale;
} SequencePanelDrawCountersObject;

extern s16 sequence_counter_offsets[];
extern void *sequence_counter_labels[];
extern void *sequence_counter_values[];
extern f32 lbl_8034B578;
extern f32 lbl_8034B580;
extern f32 lbl_8034B584;
__declspec(section ".sdata2") extern char sequence_panel_draw_counters_number_format[];
__declspec(section ".sdata2") extern char sequence_counter_format[];

extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 color);
extern void text_colour_stack_pop(s32 amount);
extern void text_queue_at_position(s16 x, s16 y, void *text);
extern void text_add_debug_line(s16 x, s16 y, void *format, ...);

void sequence_panel_draw_counters(SequencePanelDrawCountersObject *self) {
    f32 saved;
    s32 y;
    s32 x;

    x = (s32)self->x;
    y = (s32)self->y;
    saved = text_style_get_depth();
    text_style_set_depth(lbl_8034B578 + self->scale);
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);

    x = (s16)x;
    y = (s16)y;

    text_queue_at_position((s16)(x + sequence_counter_offsets[0]),
                (s16)(y + sequence_counter_offsets[1]), sequence_counter_labels[0]);
    text_add_debug_line((s16)(x + sequence_counter_offsets[0] + 0xA8),
                (s16)(y + sequence_counter_offsets[1]), sequence_counter_format,
                sequence_counter_values[0]);
    text_queue_at_position((s16)(x + sequence_counter_offsets[2]),
                (s16)(y + sequence_counter_offsets[3]), sequence_counter_labels[1]);
    text_add_debug_line((s16)(x + sequence_counter_offsets[2] + 0x90),
                (s16)(y + sequence_counter_offsets[3]), sequence_panel_draw_counters_number_format,
                sequence_counter_values[1]);
    text_queue_at_position((s16)(x + sequence_counter_offsets[6]),
                (s16)(y + sequence_counter_offsets[7]), sequence_counter_labels[3]);
    text_add_debug_line((s16)(x + sequence_counter_offsets[6] + 0xA8),
                (s16)(y + sequence_counter_offsets[7]), sequence_panel_draw_counters_number_format,
                sequence_counter_values[2]);

    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
