typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef union RouteObjectPushDrawContextWordFloat {
    f32 f;
    u32 u;
} RouteObjectPushDrawContextWordFloat;

typedef struct RouteObjectPushDrawContextPayload {
    RouteObjectPushDrawContextWordFloat value_1C;
    u32 word_20;
    u32 word_24;
    u32 word_28;
} RouteObjectPushDrawContextPayload;

typedef struct RouteObjectPushDrawContextArg {
    u32 pad_00;
    s32 mode_04;
    s32 flag_08;
    u32 pad_0C;
    u32 pad_10;
    u32 mask_14;
    u32 flags_18;
    RouteObjectPushDrawContextPayload payload;
    u32 word_2C;
    u32 word_30;
    u32 word_34;
    char pad_38[0x13E];
    u16 field_176;
} RouteObjectPushDrawContextArg;

typedef struct RouteObjectPushDrawContextContext {
    u32 flags_00;
    u32 mask_04;
    u32 flags_08;
    RouteObjectPushDrawContextPayload payload;
    u32 word_1C;
    u32 word_20;
    u32 word_24;
} RouteObjectPushDrawContextContext;

extern s32 object_draw_cull_off;
extern s32 actor_draw_state_latched;
extern f32 lbl_8034BFF0;

extern void draw_context_copy_current(RouteObjectPushDrawContextContext* context);
extern void draw_context_push(RouteObjectPushDrawContextContext* context);

void route_object_push_draw_context(RouteObjectPushDrawContextArg* arg0) {
    RouteObjectPushDrawContextContext context;

    draw_context_copy_current(&context);

    if (object_draw_cull_off == 1) {
        context.flags_00 &= ~0x100;
    }

    context.flags_00 = (context.flags_00 & ~4) | 0x800;

    if (lbl_8034BFF0 == arg0->payload.value_1C.f) {
        context.flags_08 &= ~0x800;
    } else {
        context.flags_08 |= 0x800;
    }

    if (arg0->mode_04 == 1) {
        if ((arg0->field_176 & 0x7F) < 5) {
            if (actor_draw_state_latched != -1) {
                context.flags_00 |= 0x400;
            } else {
                context.flags_00 &= ~0x400;
            }
        } else {
            context.flags_00 |= 0x400;
        }
    } else {
        context.flags_00 &= ~0x400;
    }

    context.payload = arg0->payload;
    context.mask_04 &= arg0->mask_14;
    context.flags_08 &= ~0x6000;
    context.flags_08 |= arg0->flags_18;

    if (arg0->flag_08 == 1) {
        context.flags_00 |= 0x40;
    } else {
        context.flags_00 &= ~0x40;
    }

    context.word_1C = arg0->word_30;
    context.word_20 = arg0->word_34;
    context.word_24 = arg0->word_2C;

    draw_context_push(&context);
}
