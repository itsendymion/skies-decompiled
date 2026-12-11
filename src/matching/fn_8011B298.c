typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct FadeWipeBuildParamsView {
    f32 depth_00;
    u32 fog_04;
    u32 width_08;
    u32 height_0C;
    u32 clip_10;
    s32 left_14;
    s32 top_18;
} FadeWipeBuildParamsView;

typedef struct FadeWipeBuildParamsFrame {
    u8 pad_00[0x24];
    u32 enabled_24;
    u32 mode_28;
    u32 blend_2C;
    s32 first_30;
    s32 second_34;
    FadeWipeBuildParamsView view_38;
} FadeWipeBuildParamsFrame;

typedef struct FadeWipeBuildParamsLink {
    u8 pad_00[0x10];
    FadeWipeBuildParamsFrame *frame_10;
} FadeWipeBuildParamsLink;

typedef struct FadeWipeBuildParamsObject {
    u8 pad_000[0x1C8];
    FadeWipeBuildParamsLink *link_1C8;
} FadeWipeBuildParamsObject;

typedef struct FadeWipeBuildParamsParams {
    u32 flags_00;
    s32 field_04;
    s32 first_08;
    s32 second_0C;
    f32 x_10;
    f32 width_14;
    f32 height_18;
    f32 far_1C;
    f32 depth_20;
    s16 left_24;
    s16 top_26;
    f32 field_28;
    f32 field_2C;
    f32 screen_width_30;
    f32 screen_height_34;
} FadeWipeBuildParamsParams;

extern const f32 lbl_80349F38;
extern const f32 lbl_80349F3C;
extern const f32 lbl_80349F40;
extern const f32 lbl_80349F44;

/* Retail passes params twice and the view block into this call: `addi r5, r3, 0x38`
 * (0x8011B38C) stays live in r5 into `bl fade_wipe_reset_quad` with r4 = params, and the view
 * fields are read through it (`lwz 0x8..0x18(r5)`). The accepted callee reads only r3.
 * Standing allowance (caller-side extra arguments). */
extern void fade_wipe_reset_quad(FadeWipeBuildParamsParams *params, FadeWipeBuildParamsParams *source, FadeWipeBuildParamsView *view);

s32 fade_wipe_build_params(FadeWipeBuildParamsObject *object, FadeWipeBuildParamsParams *params)
{
    FadeWipeBuildParamsFrame *frame;
    u32 mode;
    u32 blend;
    FadeWipeBuildParamsView *view;

    params->field_04 = 0;
    params->field_28 = lbl_80349F38;
    params->field_2C = lbl_80349F38;
    params->screen_width_30 = lbl_80349F3C;
    params->screen_height_34 = lbl_80349F40;
    frame = object->link_1C8->frame_10;
    params->flags_00 = 0x80000000;
    if (frame->enabled_24 != 0) {
        params->flags_00 |= 1;
    }
    mode = frame->mode_28;
    if (mode != 0) {
        params->flags_00 |= 0x10000u;
    }
    switch (mode) {
    case 1:
        params->flags_00 |= 0x1000000u;
        break;
    case 2:
        params->flags_00 |= 0x2000000u;
        break;
    }
    blend = frame->blend_2C;
    if (blend != 0) {
        params->flags_00 |= 0x10000u;
    }
    switch (blend) {
    case 1:
        params->flags_00 |= 0x4000000u;
        break;
    case 2:
        params->flags_00 |= 0x8000000u;
        break;
    }
    params->first_08 = frame->first_30;
    params->second_0C = frame->second_34;
    view = &frame->view_38;
    params->depth_20 = view->depth_00;
    if (view->fog_04 != 0) {
        params->flags_00 |= 0x200;
    }
    params->x_10 = lbl_80349F38;
    params->width_14 = (f32)view->width_08;
    params->height_18 = (f32)view->height_0C;
    params->far_1C = lbl_80349F44;
    if (view->clip_10 != 0) {
        params->flags_00 |= 0x100;
    }
    params->left_24 = view->left_14;
    params->top_26 = view->top_18;
    fade_wipe_reset_quad(params, params, view);
    return 1;
}
