typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct SwingingSpriteStepContext {
    u32 words_00[2];
    u32 flags_08;
    f32 value_0C;
    u32 words_10[6];
} SwingingSpriteStepContext;

typedef struct SwingingSpriteStepChild {
    u8 pad_00[0x08];
    f32 field_08;
    u8 pad_0C[0x04];
    f32 field_10;
    u8 pad_14[0x04];
    s32 field_18;
    u8 pad_1C[0x04];
    f32 field_20;
    f32 field_24;
    f32 field_28;
    f32 field_2C;
    u8 pad_30[0x04];
    f32 field_34;
    f32 field_38;
    f32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 *field_4C;
    s32 field_50;
} SwingingSpriteStepChild;

typedef struct SwingingSpriteStepTask {
    u8 pad_00[0x08];
    struct SwingingSpriteStepTask *parent_08;
    u8 pad_0C[0x0C];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    SwingingSpriteStepChild *child_24;
} SwingingSpriteStepTask;

extern SwingingSpriteStepContext field_draw_context_template;
extern f32 angle_sine_16bit(s32 angle);
extern void block_copy_words(void *destination, const void *source, s32 word_count);
extern void draw_context_push(SwingingSpriteStepContext *context);
extern void model_draw_posed_plain(SwingingSpriteStepChild *child);
extern void draw_context_pop(void *destination);

void swinging_sprite_step(SwingingSpriteStepTask *task) {
    SwingingSpriteStepChild *child;
    SwingingSpriteStepContext context;

    child = task->child_24;
    if ((task->parent_08->flags_18 & 0x40) != 0) {
        task->flags_18 |= 0x40;
        return;
    }

    switch (task->state_19) {
    case 0:
        child->field_44 = child->field_48;
        task->state_19++;
        /* fall through */
    case 1:
        child->field_20 = child->field_28 = child->field_38 * child->field_3C;
        if (child->field_50 == 0) {
            child->field_20 = -child->field_20;
        }
        child->field_24 = child->field_38 *
                          angle_sine_16bit((child->field_48 << 14) / child->field_44);
        child->field_08 += child->field_2C;
        child->field_10 += child->field_34;
        child->field_18 += child->field_40;
        block_copy_words(&context, &field_draw_context_template, 10);
        context.value_0C = -(f32)(child->field_44 - child->field_48) /
                           (f32)child->field_44;
        context.flags_08 |= 0x100;
        draw_context_push(&context);
        model_draw_posed_plain(child);
        draw_context_pop(0);
        *child->field_4C = 1;
        child->field_48--;
        if (child->field_48 <= 0) {
            task->state_19 = 0xFF;
        }
        break;

    case 0xFF:
        task->flags_18 |= 0x40;
    }
}
