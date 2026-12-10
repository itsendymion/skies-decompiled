/* Multi-state effect-task update recovered from retail behavior. */
typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct EffectResource {
    u32 flags;
    u8 pad_04[0x8c];
    f32 field_90;
    f32 field_94;
    u8 pad_98[0x164];
    s16 field_1FC;
} EffectResource;

typedef struct EffectInner {
    EffectResource *resource;
    u32 field_04;
    u32 field_08;
    f32 field_0C;
    f32 field_10;
    f32 field_14;
    f32 field_18;
    f32 field_1C;
    u32 field_20;
    u8 pad_24[4];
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
} EffectInner;

typedef struct EffectState {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[6];
    f32 field_20;
    EffectInner *inner;
    s16 *input;
} EffectState;

typedef struct EffectPair {
    s16 first;
    s16 second;
} EffectPair;

typedef struct EffectQuad {
    s16 first;
    s16 second;
    s16 third;
    s16 fourth;
} EffectQuad;

typedef struct EffectContext {
    u32 words[10];
} EffectContext;

extern const f32 lbl_8034C534, lbl_8034C538, lbl_8034C53C;
extern const f32 lbl_8034C540;
extern void window_effect_set_sprite_frame(EffectInner *, const EffectPair *, const EffectQuad *, s16);
extern void draw_context_init_default(EffectContext *);
extern s32 draw_context_push(const EffectContext *);
extern f32 screen_depth_map_range(f32);
extern void sprite_draw_record(void *sprite, s32 frame, s32 mode, f32 depth);
extern void draw_context_pop(s32);

#pragma fp_contract on
typedef struct ChildInput {
    f32 scale_x, scale_y, opacity;
    s16 mode, duration;
} ChildInput;
extern const f32 lbl_8034C55C, lbl_8034C578, lbl_8034C580, lbl_8034C584, lbl_8034C588;
extern const double lbl_8034C548;
extern f32 angle_sine_16bit(s32);
extern void window_effect_fading_copy_task(EffectState *);
extern void *task_layer4;
extern EffectState *task_set_task(void *, void (*)(EffectState *));
extern void *arena_allocate_tracked(u32);
extern void *memset(void *, int, u32);
extern void words_copy_block(void *, const void *, u32);
static inline void spawn_child(EffectState *parent, const ChildInput *input,
                               f32 delay) {
    EffectInner *inner;
    EffectInner *source = parent->inner;
    EffectState *child = task_set_task(task_layer4, window_effect_fading_copy_task);
    void *child_input;
    child->inner = arena_allocate_tracked(0x60);
    memset(child->inner, 0, 0x60);
    child->input = arena_allocate_tracked(0x10);
    memset(child->input, 0, 0x10);
    inner = child->inner;
    child_input = child->input;
    words_copy_block(inner, source, 0x60);
    words_copy_block(child_input, input, 0x10);
    inner->field_4E = (s32)delay;
}
void window_effect_popping_icon_task(EffectState *self) {
    EffectInner *inner = self->inner;
    f32 *anchor;
    s32 updated = 0;
    EffectResource *resource = inner->resource;
    anchor = (f32 *)((u8 *)resource + inner->field_54 * 0x24 + 0x9c);
    switch (self->state_19) {
    case 0:
        if (inner->field_04 == 0 || (u32)(inner->field_08 + 0x10000) == 0xffff) {
            resource->flags = resource->flags & 0xefffffff;
            self->state_19 = 4;
            break;
        } else {
            EffectPair pair;
            EffectQuad quad;
            pair.first = pair.second = 24;
            quad.first = quad.second = 0;
            quad.third = quad.fourth = 192;
            window_effect_set_sprite_frame(inner, &pair, &quad, 0);
            inner->field_0C = anchor[1] + inner->pair_28[0] / 2;
            inner->field_10 = anchor[2] + inner->pair_28[1] / 2;
            inner->field_18 = lbl_8034C578;
            inner->field_1C = lbl_8034C578;
            inner->field_50 = inner->field_4E;
            inner->field_40 = lbl_8034C534;
            inner->field_44 = lbl_8034C538;
            inner->field_5C = 20;
            self->field_20 = inner->field_48;
            inner->field_14 = lbl_8034C538;
            if (inner->field_50 == 0)
                self->state_19 = 1;
            else {
                self->state_19 = 2;
                inner->field_50--;
                break;
            }
        }
    case 1:
        inner->resource->flags = inner->resource->flags | 0x10000000;
        inner->field_18 =
            lbl_8034C578 -
            lbl_8034C580 * angle_sine_16bit((s32)(lbl_8034C53C *
                                             (lbl_8034C584 -
                                              lbl_8034C55C * (inner->field_5C - 10))));
        inner->field_1C =
            lbl_8034C578 -
            lbl_8034C580 * angle_sine_16bit((s32)(lbl_8034C53C *
                                             (lbl_8034C584 -
                                              lbl_8034C55C * (inner->field_5C - 10))));
        inner->field_5C--;
        if (inner->field_5C < 10) {
            inner->field_44 = lbl_8034C538;
            inner->field_1C = lbl_8034C534;
            inner->field_18 = lbl_8034C534;
            self->state_19 = 3;
        } else {
            ChildInput input;
            /* Mode zero does not consume scale_x or scale_y. */
            input.mode = 0;
            input.duration = 10;
            input.opacity = lbl_8034C588;
            spawn_child(self, &input, (f32)inner->field_5C);
        }
        updated = 1;
        break;
    case 2:
        inner->resource->flags = inner->resource->flags | 0x10000000;
        inner->field_50--;
        if (inner->field_50 <= 0)
            self->state_19 = 1;
        updated = 1;
        break;
    case 3:
        inner->resource->flags = inner->resource->flags | 0x10000000;
        inner->field_5C--;
        if (inner->field_5C < 0) {
            inner->resource->flags = inner->resource->flags & 0xefffffff;
            inner->resource->flags = inner->resource->flags | 0x00200000;
            inner->resource->field_1FC = 30;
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
        EffectContext context;
        f32 depth;
        inner->field_0C = anchor[1] + inner->pair_28[0] / 2;
        inner->field_10 = anchor[2] + inner->pair_28[1] / 2;
        draw_context_init_default(&context);
        inner->field_20 = (s32)(lbl_8034C53C * inner->field_44);
        ((f32 *)context.words)[3] = inner->field_40;
        ((f32 *)context.words)[4] = lbl_8034C534;
        ((f32 *)context.words)[5] = lbl_8034C534;
        ((f32 *)context.words)[6] = lbl_8034C534;
        depth = (lbl_8034C540 + inner->field_48) - lbl_8034C548 * inner->field_4E;
        if (draw_context_push(&context)) {
            sprite_draw_record(&inner->field_0C, 0, 0x22, screen_depth_map_range(depth));
            draw_context_pop(0);
        }
    }
}
