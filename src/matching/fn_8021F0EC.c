typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct WindowEffectFadingCopyTaskInner {
    u8 pad_00[4];
    u32 field_04;
    u32 field_08;
    f32 field_0C;
    u8 pad_10[8];
    f32 field_18;
    f32 field_1C;
    s32 field_20;
    u8 pad_24[0x1C];
    f32 field_40;
    f32 field_44;
    f32 field_48;
    u8 pad_4C[2];
    s16 field_4E;
    u8 pad_50[0x0C];
    s16 field_5C;
    s16 field_5E;
} WindowEffectFadingCopyTaskInner;

typedef struct WindowEffectFadingCopyTaskEvent {
    f32 first;
    f32 second;
    f32 third;
    s16 kind;
    s16 duration;
} WindowEffectFadingCopyTaskEvent;

typedef struct WindowEffectFadingCopyTaskState {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[6];
    f32 field_20;
    WindowEffectFadingCopyTaskInner *inner;
    WindowEffectFadingCopyTaskEvent *input;
} WindowEffectFadingCopyTaskState;

typedef struct WindowEffectFadingCopyTaskContext {
    u32 words[10];
} WindowEffectFadingCopyTaskContext;

extern const f32 lbl_8034C538;
extern const f32 lbl_8034C53C;
extern const f32 lbl_8034C540;
extern const f64 lbl_8034C548;
extern void *ship_battle_model;

extern void draw_context_init_default(WindowEffectFadingCopyTaskContext *context);
extern void status_window_set_alpha_and_tint(WindowEffectFadingCopyTaskContext *context, f32 value, s16 index);
extern s32 draw_context_push(const WindowEffectFadingCopyTaskContext *context);
extern f32 screen_depth_map_range(f32 value);
extern void sprite_draw_record(void *sprite, s32 frame, s32 mode, f32 depth);
extern void draw_context_pop(s32 mode);

void window_effect_fading_copy_task(WindowEffectFadingCopyTaskState *self)
{
    WindowEffectFadingCopyTaskInner *inner = self->inner;
    WindowEffectFadingCopyTaskEvent *event = self->input;
    s32 updated = 0;
    WindowEffectFadingCopyTaskContext context;
    f32 phase;

    if (ship_battle_model == 0 && self->state_19 <= 1) {
        self->state_19 = 2;
    }
    switch (self->state_19) {
    case 0:
        if (inner->field_04 == 0 || (u32)(inner->field_08 + 0x10000) == 0xffff) {
            self->state_19 = 2;
            break;
        }
        inner->field_5C = event->duration;
        self->field_20 = inner->field_48;
        self->state_19 = 1;
        /* fall through */
    case 1:
        switch (event->kind) {
        case 0:
            break;
        case 1:
            inner->field_18 = inner->field_18 + event->first;
            inner->field_1C = inner->field_1C + event->second;
            break;
        }
        inner->field_40 = (f32)inner->field_5C * (event->third / (f32)event->duration);
        if (inner->field_40 <= lbl_8034C538) {
            inner->field_40 = lbl_8034C538;
        }
        inner->field_5C--;
        if (inner->field_5C <= 0) {
            self->state_19 = 2;
        }
        updated = 1;
        break;
    case 2:
        self->state_19 = 3;
        break;
    case 3:
        self->flags_18 |= 0x40;
        break;
    }

    if (updated == 1) {
        draw_context_init_default(&context);
        inner->field_20 = (s32)(lbl_8034C53C * inner->field_44);
        status_window_set_alpha_and_tint(&context, inner->field_40, inner->field_5E);
        phase = (f32)((lbl_8034C540 + inner->field_48) - lbl_8034C548 * (f64)inner->field_4E);
        if (draw_context_push(&context) != 0) {
            sprite_draw_record(&inner->field_0C, 0, 0x23, screen_depth_map_range(phase));
            draw_context_pop(0);
        }
    }
}
