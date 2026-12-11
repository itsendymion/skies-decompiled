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

extern s16 lbl_802EBCC0[];
extern void *lbl_802EBCB0[];
extern void *lbl_803073F0[];
extern f32 lbl_8034B578;
extern f32 lbl_8034B580;
extern f32 lbl_8034B584;
__declspec(section ".sdata2") extern char lbl_8034B588[];
__declspec(section ".sdata2") extern char lbl_8034B598[];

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

    text_queue_at_position((s16)(x + lbl_802EBCC0[0]),
                (s16)(y + lbl_802EBCC0[1]), lbl_802EBCB0[0]);
    text_add_debug_line((s16)(x + lbl_802EBCC0[0] + 0xA8),
                (s16)(y + lbl_802EBCC0[1]), lbl_8034B598,
                lbl_803073F0[0]);
    text_queue_at_position((s16)(x + lbl_802EBCC0[2]),
                (s16)(y + lbl_802EBCC0[3]), lbl_802EBCB0[1]);
    text_add_debug_line((s16)(x + lbl_802EBCC0[2] + 0x90),
                (s16)(y + lbl_802EBCC0[3]), lbl_8034B588,
                lbl_803073F0[1]);
    text_queue_at_position((s16)(x + lbl_802EBCC0[6]),
                (s16)(y + lbl_802EBCC0[7]), lbl_802EBCB0[3]);
    text_add_debug_line((s16)(x + lbl_802EBCC0[6] + 0xA8),
                (s16)(y + lbl_802EBCC0[7]), lbl_8034B588,
                lbl_803073F0[2]);

    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
