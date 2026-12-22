typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct SequencePanelDrawCountersAltObject {
    u8 pad_00[0x2C];
    f32 x;
    f32 y;
    u8 pad_34[0x40];
    f32 scale;
} SequencePanelDrawCountersAltObject;

typedef struct SequencePanelDrawCountersAltStatus {
    u8 pad_00[0x25];
    u8 count_25;
    u8 pad_26[2];
    u32 value_28;
} SequencePanelDrawCountersAltStatus;

extern s16 sequence_counter_offsets[];
extern const char *sequence_counter_labels[];
extern SequencePanelDrawCountersAltStatus lbl_8030741C;
extern f32 lbl_8034B578;
__declspec(section ".sdata2") extern char sequence_panel_draw_counters_number_format[];
__declspec(section ".sdata2") extern char sequence_counter_format[];

extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 color);
extern void text_colour_stack_pop(s32 amount);
struct Fn801E2EE4Node;
extern struct Fn801E2EE4Node *text_queue_at_position(s16 x, s16 y, const char *text);
struct Fn801E3010Node;
extern struct Fn801E3010Node *text_add_debug_line(s16 x, s16 y, const char *format, ...);

void sequence_panel_draw_counters_alt(SequencePanelDrawCountersAltObject *self) {
    s32 pos_x;
    s32 pos_y;
    f32 saved;
    /* Never assigned: retail passes the low half of the caller's r31 (recovered retail UB). */
    u16 unset;
    s16 y;
    s16 x;

    pos_x = (s32)self->x;
    pos_y = (s32)self->y;
    saved = text_style_get_depth();
    text_style_set_depth(lbl_8034B578 + self->scale);
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);

    x = pos_x;
    y = pos_y;

    text_queue_at_position(x + sequence_counter_offsets[0],
                y + sequence_counter_offsets[1], sequence_counter_labels[0]);
    text_add_debug_line(x + sequence_counter_offsets[0] + 0xA8,
                y + sequence_counter_offsets[1], sequence_counter_format,
                lbl_8030741C.count_25);
    text_queue_at_position(x + sequence_counter_offsets[2],
                y + sequence_counter_offsets[3], sequence_counter_labels[1]);
    text_add_debug_line(x + sequence_counter_offsets[2] + 0x90,
                y + sequence_counter_offsets[3], sequence_panel_draw_counters_number_format, unset);
    text_queue_at_position(x + sequence_counter_offsets[4],
                y + sequence_counter_offsets[5], sequence_counter_labels[2]);
    text_add_debug_line(x + sequence_counter_offsets[4] + 0x90,
                y + sequence_counter_offsets[5], sequence_panel_draw_counters_number_format,
                (s32)lbl_8030741C.value_28);

    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
