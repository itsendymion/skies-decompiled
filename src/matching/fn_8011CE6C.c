typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ScreenFx1OverlayStepVertex {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} ScreenFx1OverlayStepVertex;

typedef struct ScreenFx1OverlayStepData {
    u8 pad_00[0x08];
    s32 state_08;
    u8 pad_0C[0x08];
    f32 depth_14;
    u8 pad_18[0x0C];
    void *buffer_24;
    void *buffer_28;
    u8 pad_2C[0x10];
    u8 manager_3C[0x04];
} ScreenFx1OverlayStepData;

typedef struct ScreenFx1OverlayStepSource {
    u8 pad_00[0x19];
    u8 kind_19;
} ScreenFx1OverlayStepSource;

typedef struct ScreenFx1OverlayStepOwner {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 pad_19[0x0B];
    ScreenFx1OverlayStepData *data_24;
    u8 pad_28[0x04];
    ScreenFx1OverlayStepSource *source_2C;
} ScreenFx1OverlayStepOwner;

typedef struct ScreenFx1OverlayStepContext {
    u32 words[10];
} ScreenFx1OverlayStepContext;

extern const f32 lbl_80349F98;
extern const f32 lbl_80349F9C;
extern const f32 lbl_80349FA0;
extern const f32 lbl_80349FA4;
extern const f32 lbl_80349FA8;

extern void debug_text_set_glyph_size(s32 value);
extern void capture_copy_frame(void);
extern void draw_context_init_default(ScreenFx1OverlayStepContext *context);
extern void effect_blend_mode_apply(ScreenFx1OverlayStepContext *context, s32 mode, u8 *value);
extern void draw_context_push(ScreenFx1OverlayStepContext *context);
extern void render_set_texture_filter(s32 mode);
extern void render_texture_bind_by_key(void *resource);
extern void primitive_textured_strip_2d(ScreenFx1OverlayStepVertex *vertices, s32 count, s32 mode);
extern s32 draw_context_pop(s32 mode);
extern void screen_fx1_draw_capture(ScreenFx1OverlayStepOwner *owner);
extern void arena_free_list0(void *buffer);
extern void render_texture_release_list(void *manager);

void screen_fx1_overlay_step(ScreenFx1OverlayStepOwner *owner) {
    ScreenFx1OverlayStepVertex vertices[4];
    ScreenFx1OverlayStepContext context;
    u8 value = 0xFF;
    ScreenFx1OverlayStepData *data;
    f32 depth;

    if ((owner->flags_18 & 0x20) != 0) {
        owner->flags_18 |= 0x40;
    } else {
        data = owner->data_24;
        debug_text_set_glyph_size(0xC);
        if (owner->source_2C->kind_19 == 2) {
            capture_copy_frame();
            draw_context_init_default(&context);
            effect_blend_mode_apply(&context, 0, &value);
            draw_context_push(&context);

            depth = data->depth_14;
            vertices[0].x = vertices[1].x = lbl_80349FA0;
            vertices[2].x = vertices[3].x = lbl_80349F98;
            vertices[0].y = vertices[2].y = lbl_80349FA0;
            vertices[1].y = vertices[3].y = lbl_80349F9C;
            vertices[0].z = vertices[1].z = vertices[2].z = vertices[3].z = depth;
            vertices[0].u = vertices[1].u = lbl_80349FA0;
            vertices[2].u = vertices[3].u = lbl_80349FA4;
            vertices[0].v = vertices[2].v = lbl_80349FA0;
            vertices[1].v = vertices[3].v = lbl_80349FA8;
            vertices[0].color = vertices[1].color = vertices[2].color = vertices[3].color = 0xFFFFFFFF;

            render_set_texture_filter(0);
            render_texture_bind_by_key((void *)0x1869E);
            primitive_textured_strip_2d(vertices, 4, 0);
            render_set_texture_filter(0x2000);
            draw_context_pop(0);

            switch (data->state_08) {
            case 0:
                screen_fx1_draw_capture(owner);
                break;
            case 1:
            case 2:
                break;
            }
        } else {
            switch (data->state_08) {
            case 0:
            case 1:
                if (data->buffer_24 != 0) {
                    arena_free_list0(data->buffer_24);
                    data->buffer_24 = 0;
                }
                if (data->buffer_28 != 0) {
                    arena_free_list0(data->buffer_28);
                    data->buffer_28 = 0;
                }
                render_texture_release_list(owner->data_24->manager_3C);
                break;
            }
            owner->flags_18 |= 0x40;
        }
    }
}
