typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef union Fn8009D88CWordFloat {
    f32 f;
    u32 u;
} Fn8009D88CWordFloat;

typedef struct Fn8009D88CPayload {
    Fn8009D88CWordFloat value_1C;
    u32 word_20;
    u32 word_24;
    u32 word_28;
} Fn8009D88CPayload;

typedef struct Fn8009D88CArg {
    unsigned char pad_00[0x14];
    u32 mask_14;
    u32 flags_18;
    Fn8009D88CPayload payload;
    u32 word_2C;
    u32 word_30;
    u32 word_34;
} Fn8009D88CArg;

typedef struct Fn8009D88CContext {
    u32 flags_00;
    u32 mask_04;
    u32 flags_08;
    Fn8009D88CPayload payload;
    u32 word_1C;
    u32 word_20;
    u32 word_24;
} Fn8009D88CContext;

extern s32 object_draw_cull_off;
extern f32 lbl_80348D70;

extern void draw_context_copy_current(Fn8009D88CContext* context);
extern void draw_context_push(Fn8009D88CContext* context);

void effect_object_draw_context_push(Fn8009D88CArg* arg0) {
    Fn8009D88CContext context;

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
