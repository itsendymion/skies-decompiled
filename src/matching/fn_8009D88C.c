typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef union EffectObjectDrawContextPushWordFloat {
    f32 f;
    u32 u;
} EffectObjectDrawContextPushWordFloat;

typedef struct EffectObjectDrawContextPushPayload {
    EffectObjectDrawContextPushWordFloat value_1C;
    u32 word_20;
    u32 word_24;
    u32 word_28;
} EffectObjectDrawContextPushPayload;

typedef struct EffectObjectDrawContextPushArg {
    unsigned char pad_00[0x14];
    u32 mask_14;
    u32 flags_18;
    EffectObjectDrawContextPushPayload payload;
    u32 word_2C;
    u32 word_30;
    u32 word_34;
} EffectObjectDrawContextPushArg;

typedef struct EffectObjectDrawContextPushContext {
    u32 flags_00;
    u32 mask_04;
    u32 flags_08;
    EffectObjectDrawContextPushPayload payload;
    u32 word_1C;
    u32 word_20;
    u32 word_24;
} EffectObjectDrawContextPushContext;

extern s32 object_draw_cull_off;
extern f32 lbl_80348D70;

extern void draw_context_copy_current(EffectObjectDrawContextPushContext* context);
extern void draw_context_push(EffectObjectDrawContextPushContext* context);

void effect_object_draw_context_push(EffectObjectDrawContextPushArg* arg0) {
    EffectObjectDrawContextPushContext context;

    draw_context_copy_current(&context);

    if (object_draw_cull_off == 1) {
        context.flags_00 &= ~0x100;
    }

    /* Retail preserves these intermediate flag writes before replacing them. */
    context.flags_00 &= ~0x204;
    context.flags_00 = 0x820;

    if (arg0->payload.value_1C.f == lbl_80348D70) {
        context.flags_08 &= ~0x800;
    } else {
        context.flags_08 |= 0x800;
    }

    context.flags_00 &= ~0x400;

    context.payload = arg0->payload;
    context.mask_04 &= arg0->mask_14;
    context.flags_08 &= ~0x6000;
    context.flags_08 |= arg0->flags_18;

    context.flags_00 &= ~0x40;

    context.word_1C = arg0->word_30;
    context.word_20 = arg0->word_34;
    context.word_24 = arg0->word_2C;

    draw_context_push(&context);
}
