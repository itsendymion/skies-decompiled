typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef signed short s16;
typedef float f32;

typedef struct FadeWipeDrawData {
    u32 flags_00;
    s32 frame_04;
    s32 timer_08;
    s32 limit_0C;
    u8 resource_10[0x14];
    s16 width_24;
    s16 height_26;
    u8 pad_28[0x10];
    u8 vertices_38[0x14];
    u32 color_4C;
    u8 pad_50[0x14];
    u32 color_64;
    u8 pad_68[0x14];
    u32 color_7C;
    u8 pad_80[0x14];
    u32 color_94;
} FadeWipeDrawData;

typedef struct FadeWipeDrawOwner {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 pad_19[0x0B];
    FadeWipeDrawData *data_24;
} FadeWipeDrawOwner;

typedef struct FadeWipeDrawContext {
    u32 words[10];
} FadeWipeDrawContext;

extern s32 fade_wipe_drawing;
extern FadeWipeDrawOwner *fade_wipe_node;
extern const f32 lbl_80349F44;
extern const f32 lbl_80349F58;
extern const double lbl_80349F60;
extern const f32 lbl_80349F68;
extern const f32 lbl_80349F6C;

extern void render_set_blend_side(s32 index, s32 value);
extern void capture_copy_frame(void);
extern void draw_context_init_default(FadeWipeDrawContext *context);
extern void draw_context_push(FadeWipeDrawContext *context);
extern void render_texture_bind_by_key(void *resource);
extern void primitive_textured_strip_2d(void *vertices, s32 count, s32 mode);
extern s32 draw_context_pop(s32 mode);
extern void bspline_value_1d(void *resource, s32 mode, s32 channel,
                        f32 *result, f32 frame);
extern s32 fn_8025A1A4(f32 value);
extern void fade_wipe_update_bounds(FadeWipeDrawData *data);

void fade_wipe_draw(void) {
    FadeWipeDrawOwner *owner;
    FadeWipeDrawData *data;
    FadeWipeDrawContext context_active;
    FadeWipeDrawContext context_terminal;
    f32 sample;
    f32 ratio;
    u32 color;
    u32 alpha;
    s32 timer;
    s32 frame;

    if (fade_wipe_drawing != 0) {
        if (fade_wipe_node == 0) {
            return;
        }

        render_set_blend_side(0, 8);
        render_set_blend_side(1, 6);
        owner = fade_wipe_node;
        data = owner->data_24;

        if ((data->flags_00 & 0x80000000) != 0) {
            capture_copy_frame();
            data->flags_00 = (data->flags_00 << 1) >> 1;
        }

        timer = data->timer_08;
        data->timer_08 = timer - 1;
        if (timer > 0) {
            if ((data->flags_00 & 0x100) != 0) {
                draw_context_init_default(&context_active);
                context_active.words[7] = data->width_24;
                context_active.words[8] = data->height_26;
                draw_context_push(&context_active);
            }

            render_texture_bind_by_key((void *)0x1869E);
            primitive_textured_strip_2d((u8 *)data + 0x38, 4, 1);

            if ((data->flags_00 & 0x100) != 0) {
                draw_context_pop(0);
            }
            return;
        }

        if ((data->flags_00 & 1) != 0) {
            ratio = (f32)data->frame_04 / (f32)data->limit_0C;
            color = data->color_4C & 0x00FFFFFF;
            if ((data->flags_00 & 0x200) != 0) {
                bspline_value_1d(data->resource_10, 4, 3, &sample, ratio);
                ratio = lbl_80349F58 * (lbl_80349F44 - sample);
                alpha = (u32)fn_8025A1A4(lbl_80349F68 * ratio) << 24;
            } else {
                alpha = (u32)fn_8025A1A4(lbl_80349F68 *
                                         (lbl_80349F6C - ratio)) << 24;
            }
            color |= alpha;
            data->color_94 = color;
            data->color_7C = color;
            data->color_64 = color;
            data->color_4C = color;
        }

        if ((data->flags_00 & 0x10000) != 0) {
            fade_wipe_update_bounds(data);
        }

        if ((data->flags_00 & 0x100) != 0) {
            draw_context_init_default(&context_terminal);
            context_terminal.words[7] = data->width_24;
            context_terminal.words[8] = data->height_26;
            draw_context_push(&context_terminal);
        }

        render_texture_bind_by_key((void *)0x1869E);
        primitive_textured_strip_2d((u8 *)data + 0x38, 4, 1);

        if ((data->flags_00 & 0x100) != 0) {
            draw_context_pop(0);
        }

        frame = data->frame_04;
        data->frame_04 = frame + 1;
        if (frame >= data->limit_0C) {
            fade_wipe_drawing = 0;
            fade_wipe_node = 0;
            owner->flags_18 |= 0x40;
        }
        return;
    }

    owner = fade_wipe_node;
    if (owner != 0) {
        fade_wipe_drawing = 0;
        fade_wipe_node = 0;
        owner->flags_18 |= 0x40;
    }
}
