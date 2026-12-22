/* Multi-state effect-task update recovered from retail behavior. */
typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct WindowEffectDigitTaskResource {
    u32 flags;
    u8 pad_04[0x8c];
    f32 field_90;
    f32 field_94;
    u8 pad_98[0x164];
    s16 field_1FC;
} WindowEffectDigitTaskResource;

typedef struct WindowEffectDigitTaskInner {
    WindowEffectDigitTaskResource *resource;
    u32 field_04;
    u32 field_08;
    f32 field_0C;
    f32 field_10;
    f32 field_14;
    f32 field_18;
    f32 field_1C;
    u8 pad_20[8];
    s16 *pair_28;
    u8 pad_2C[0x14];
    f32 field_40;
    f32 field_44;
    f32 field_48;
    u8 pad_4C[2];
    s16 field_4E;
    s16 field_50;
    s16 field_52;
    s16 field_54;
    u8 pad_56[6];
    s16 field_5C;
    s16 field_5E;
} WindowEffectDigitTaskInner;

typedef struct WindowEffectDigitTaskState {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[6];
    f32 field_20;
    WindowEffectDigitTaskInner *inner;
    s16 *input;
} WindowEffectDigitTaskState;

typedef struct WindowEffectDigitTaskPair {
    s16 first;
    s16 second;
} WindowEffectDigitTaskPair;

typedef struct WindowEffectDigitTaskQuad {
    s16 first;
    s16 second;
    s16 third;
    s16 fourth;
} WindowEffectDigitTaskQuad;

typedef struct WindowEffectDigitTaskEvent {
    f32 first;
    f32 second;
    f32 third;
    s16 kind;
    s16 duration;
} WindowEffectDigitTaskEvent;

typedef struct WindowEffectDigitTaskContext {
    u32 words[10];
} WindowEffectDigitTaskContext;

extern const f32 lbl_8034C534;
extern const f32 lbl_8034C538;
extern const f32 lbl_8034C53C;
extern const double lbl_8034C550;
extern const f32 lbl_8034C558;
extern const f32 lbl_8034C55C;
extern const f32 lbl_8034C560;
extern const f32 lbl_8034C564;
extern const f32 lbl_8034C568;
extern void *task_layer4;
extern s32 main_mode;
extern void *ship_battle_model;
extern u8 main_mode_states[];

extern void window_effect_set_sprite_frame(WindowEffectDigitTaskInner *, const WindowEffectDigitTaskPair *,
                        const WindowEffectDigitTaskQuad *, s16);
extern f32 angle_sine_16bit(s32);
extern WindowEffectDigitTaskState *task_set_task(void *, void (*)(WindowEffectDigitTaskState *));
extern void window_effect_fading_copy_task(WindowEffectDigitTaskState *);
extern void *arena_allocate_tracked(u32);
extern void *memset(void *, s32, u32);
extern void words_copy_block(void *, const void *, u32);
extern void draw_context_init_default(WindowEffectDigitTaskContext *);
extern void status_window_set_alpha_and_tint(WindowEffectDigitTaskContext *, f32, s16);
extern s32 draw_context_push(const WindowEffectDigitTaskContext *);
extern f32 screen_depth_map_range(f32);
extern void sprite_draw_record(void *sprite, s32 frame, s32 mode, f32 depth);
extern void draw_context_pop(s32);

void window_effect_digit_task(WindowEffectDigitTaskState *self)
{
    WindowEffectDigitTaskInner *inner = self->inner;
    s32 updated = 0;
    s32 vertical_adjustment = 0;

    switch (self->state_19) {
    case 0:
        if (inner->field_04 == 0 || (u32)(inner->field_08 + 0x10000) == 0xffff) {
            inner->resource->flags &= 0xEFFFFFFF;
            self->state_19 = 4;
            break;
        } else {
            WindowEffectDigitTaskPair pair;
            WindowEffectDigitTaskQuad quad;

            pair.first = 0x0d;
            pair.second = 0x10;
            quad.first = (inner->field_52 % 4) * 0x38;
            quad.second = (inner->field_52 / 4) * 0x44;
            quad.third = quad.first + 0x34;
            quad.fourth = quad.second + 0x40;
            window_effect_set_sprite_frame(inner, &pair, &quad, 0);

            inner->field_18 = lbl_8034C534;
            inner->field_1C = lbl_8034C534;
            inner->field_50 = inner->field_54 * 3;
            inner->field_40 = lbl_8034C538;
            inner->field_44 = lbl_8034C538;
            inner->field_5C = 0x28;
            inner->field_14 = lbl_8034C538;
            self->field_20 = inner->field_48;
            if (inner->field_50 == 0) {
                self->state_19 = 1;
            } else {
                self->state_19 = 2;
                inner->field_5C--;
                inner->field_50--;
                break;
            }
        }
        /* fall through */
    case 1:
        {
            WindowEffectDigitTaskResource *resource = inner->resource;
            resource->flags = resource->flags | 0x00400000;
        }
        if (inner->field_5C > 0x14 - inner->field_54 * 3) {
            s32 angle = (0x28 - inner->field_54 * 3) - inner->field_5C;
            f32 sampled = angle_sine_16bit((s32)(lbl_8034C53C *
                                           (lbl_8034C55C * angle)));
            vertical_adjustment = (s32)(lbl_8034C558 * sampled);
        }
        if (inner->field_5C == 0x1e - inner->field_54 * 3) {
            WindowEffectDigitTaskEvent event;
            void *new_input;
            WindowEffectDigitTaskState *spawned;
            WindowEffectDigitTaskInner *old_inner;
            WindowEffectDigitTaskInner *new_inner;

            event.kind = 1;
            event.duration = 0x0a;
            event.first = lbl_8034C560;
            event.second = lbl_8034C560;
            event.third = lbl_8034C534;
            old_inner = self->inner;
            spawned = task_set_task(task_layer4, window_effect_fading_copy_task);
            spawned->inner = arena_allocate_tracked(0x60);
            memset(spawned->inner, 0, 0x60);
            spawned->input = arena_allocate_tracked(0x10);
            memset(spawned->input, 0, 0x10);
            new_inner = spawned->inner;
            new_input = spawned->input;
            words_copy_block(new_inner, old_inner, 0x60);
            words_copy_block(new_input, &event, 0x10);
            new_inner->field_4E = 0;
        }
        inner->field_40 = inner->field_40 + lbl_8034C564;
        if (inner->field_40 >= lbl_8034C534) {
            inner->field_40 = lbl_8034C534;
        }
        inner->field_5C--;
        if (inner->field_5C < 0x14 - inner->field_54 * 3) {
            inner->field_44 = lbl_8034C538;
            inner->field_1C = lbl_8034C534;
            inner->field_18 = lbl_8034C534;
            self->state_19 = 3;
        }
        updated = 1;
        break;

    case 2:
        {
            WindowEffectDigitTaskResource *resource = inner->resource;
            resource->flags = resource->flags | 0x00400000;
        }
        inner->field_5C--;
        inner->field_50--;
        if (inner->field_50 <= 0) {
            self->state_19 = 1;
        }
        updated = 1;
        break;

    case 3:
        {
            WindowEffectDigitTaskResource *resource = inner->resource;
            resource->flags = resource->flags | 0x00400000;
        }
        inner->field_5C--;
        if (inner->field_5C < 0) {
            inner->resource->flags &= 0xFFBFFFFF;
            inner->resource->flags = inner->resource->flags | 0x00200000;
            inner->resource->field_1FC = 0x0a;
            self->state_19 = 4;
        }
        updated = 1;
        break;

    case 4:
        self->state_19 = 5;
        break;

    case 5:
        self->flags_18 |= 0x40;
        break;
    }

    if (updated == 1) {
        WindowEffectDigitTaskContext context;
        f32 phase;

        inner->field_0C = inner->resource->field_90 +
                          (f32)(inner->field_54 * 0x0d) +
                          (f32)(inner->pair_28[0] / 2);
        inner->field_10 = inner->resource->field_94 +
                          (f32)(inner->pair_28[1] / 2);
        inner->field_10 -= (f32)(s16)vertical_adjustment;
        draw_context_init_default(&context);
        status_window_set_alpha_and_tint(&context, inner->field_40, inner->field_5E);
        phase = inner->field_48 - lbl_8034C568;
        if (main_mode == 6) {
            if (ship_battle_model != 0 && *(s32 *)(main_mode_states + 0x18) != 0x0f &&
                draw_context_push(&context) != 0) {
                phase = screen_depth_map_range(phase);
                sprite_draw_record(&inner->field_0C, 0, 0x22, phase);
                draw_context_pop(0);
            }
        } else {
            if (draw_context_push(&context) != 0) {
                phase = screen_depth_map_range(phase);
                sprite_draw_record(&inner->field_0C, 0, 0x22, phase);
                draw_context_pop(0);
            }
        }
    }
}
