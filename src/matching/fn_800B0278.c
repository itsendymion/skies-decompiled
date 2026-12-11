typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ScreenTransitionWaveDrawVertex {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} ScreenTransitionWaveDrawVertex;

typedef struct ScreenTransitionWaveDrawWave {
    ScreenTransitionWaveDrawVertex *vertices_00;
    s16 count_04;
    s16 state_06;
    f32 scale_08;
    f32 height_0C;
    f32 phase_10;
    f32 phase2_14;
    f32 speed_18;
} ScreenTransitionWaveDrawWave;

typedef struct ScreenTransitionWaveDrawScreen {
    u32 pad_00;
    u8 record_04[0x20];
    s32 mode_24;
    u8 pad_28[0x70];
} ScreenTransitionWaveDrawScreen;

extern ScreenTransitionWaveDrawWave screen_transition_wave;
extern ScreenTransitionWaveDrawScreen screen_transition_render;
extern const f32 lbl_80348E70;   /* 1.0f */
extern const f32 lbl_80348E74;   /* 0.25f */
extern const f32 lbl_80348E88;   /* 0.0f */
extern const f32 lbl_80348E94;   /* 0.625f */
extern const f32 lbl_80348E98;   /* 0.9375f */
extern const f32 lbl_80348EB4;   /* 0.001953125f */
extern const f32 lbl_80348EB8;   /* 0.0009765625f */
extern const f32 lbl_80348EBC;   /* -0.01f */
extern const f32 lbl_80348EC0;   /* 1280.0f */
extern const f32 lbl_80348EC4;   /* 0.0049087387f */
extern const double lbl_80348EC8; /* 10430.37835 */
extern const f32 lbl_80348ED0;   /* 960.0f */
extern const f32 lbl_80348ED4;   /* 0.006544984f */
extern const f32 lbl_80348ED8;   /* 0.5f */
extern const f32 lbl_80348EDC;   /* 0.6666f */
extern const f32 lbl_80348EE0;   /* 3.1415927f */
extern const f32 lbl_80348EE4;   /* 6.2831855f */
extern const f32 lbl_80348EE8;   /* -3.1415927f */

extern int draw_context_push(const void *record);
extern int draw_context_pop(void *record);
extern s32 render_texture_bind_by_key(s32 id);
extern void primitive_textured_strip_2d(ScreenTransitionWaveDrawVertex *vertices, s32 count, s32 mode);
extern f32 angle_sine_16bit(s32 angle);
extern f32 angle_cosine_16bit(s32 angle);

void screen_transition_wave_draw(void)
{
    f32 base;
    f32 ratio;
    f32 freq;
    f32 wave_value;
    f32 height;
    s32 i;
    f32 amp;
    ScreenTransitionWaveDrawVertex *pair;
    f32 scale_uv;
    f32 step = 0.0f;

    pair = screen_transition_wave.vertices_00;
    switch (screen_transition_wave.state_06) {
    case 2:
        step = lbl_80348EBC;
    case 0:
        base = lbl_80348E74 * (lbl_80348EC4 * screen_transition_wave.scale_08);
        ratio = lbl_80348EC0 / (f32)screen_transition_wave.count_04;
        freq = base * ratio;
        amp = lbl_80348EB4 * screen_transition_wave.height_0C;
        scale_uv = lbl_80348E98;
        {
        for (i = 0; i < screen_transition_wave.count_04; i += 2) {
            wave_value = amp * angle_sine_16bit((s32)(lbl_80348EC8 * (freq * (f32)i + screen_transition_wave.phase_10)));
            if (wave_value > 0.0f) {
                pair[0].v = wave_value;
                pair[0].z += step;
                pair[1].v = lbl_80348E98;
                pair[1].z += step;
                pair += 2;
            } else {
                pair[0].v = 0.0f;
                pair[0].z += step;
                pair[1].v = lbl_80348E98 + wave_value;
                pair[1].z += step;
                pair += 2;
            }
        }
        }
        break;
    case 3:
        step = lbl_80348EBC;
    case 1:
        base = lbl_80348E74 * (lbl_80348ED4 * screen_transition_wave.scale_08);
        ratio = lbl_80348ED0 / (f32)screen_transition_wave.count_04;
        freq = base * ratio;
        amp = lbl_80348EB8 * screen_transition_wave.height_0C;
        scale_uv = lbl_80348E94;
        {
        for (i = 0; i < screen_transition_wave.count_04; i += 2) {
            wave_value = amp * angle_sine_16bit((s32)(lbl_80348EC8 * (freq * (f32)i + screen_transition_wave.phase_10)));
            if (wave_value > 0.0f) {
                pair[0].u = wave_value;
                pair[0].z += step;
                pair[1].u = lbl_80348E94;
                pair[1].z += step;
                pair += 2;
            } else {
                pair[0].u = 0.0f;
                pair[0].z += step;
                pair[1].u = lbl_80348E94 + wave_value;
                pair[1].z += step;
                pair += 2;
            }
        }
        }
        break;
    }

    draw_context_push(screen_transition_render.record_04);
    render_texture_bind_by_key(0x1869E);
    primitive_textured_strip_2d(screen_transition_wave.vertices_00, screen_transition_wave.count_04, 0);
    draw_context_pop(0);

    switch (screen_transition_wave.state_06) {
    case 2:
        pair = screen_transition_wave.vertices_00;
        {
        for (i = 0; i < screen_transition_wave.count_04; i += 2) {
            height = -(lbl_80348ED8 * ((amp * angle_cosine_16bit((s32)(lbl_80348EC8 * (freq * (f32)i + screen_transition_wave.phase2_14)))) * (lbl_80348E70 + angle_cosine_16bit((s32)screen_transition_wave.phase2_14))));
            if (height > 0.0f) {
                pair[0].v = height;
                pair[0].z -= step;
                pair[1].v = scale_uv;
                pair[1].z -= step;
                pair += 2;
            } else {
                pair[0].v = 0.0f;
                pair[0].z -= step;
                pair[1].v = scale_uv + height;
                pair[1].z -= step;
                pair += 2;
            }
        }
        }
        screen_transition_render.mode_24 = 10;
        draw_context_push(screen_transition_render.record_04);
        render_texture_bind_by_key(0x1869E);
        primitive_textured_strip_2d(screen_transition_wave.vertices_00, screen_transition_wave.count_04, 1);
        screen_transition_render.mode_24 = 6;
        draw_context_pop(0);
        break;
    case 3:
        pair = screen_transition_wave.vertices_00;
        {
        for (i = 0; i < screen_transition_wave.count_04; i += 2) {
            height = -(lbl_80348ED8 * ((amp * angle_cosine_16bit((s32)(lbl_80348EC8 * (freq * (f32)i + screen_transition_wave.phase2_14)))) * (lbl_80348E70 + angle_cosine_16bit((s32)screen_transition_wave.phase2_14))));
            if (height > 0.0f) {
                pair[0].u = height;
                pair[0].z -= step;
                pair[1].u = scale_uv;
                pair[1].z -= step;
                pair += 2;
            } else {
                pair[0].u = 0.0f;
                pair[0].z -= step;
                pair[1].u = scale_uv + height;
                pair[1].z -= step;
                pair += 2;
            }
        }
        }
        screen_transition_render.mode_24 = 10;
        draw_context_push(screen_transition_render.record_04);
        render_texture_bind_by_key(0x1869E);
        primitive_textured_strip_2d(screen_transition_wave.vertices_00, screen_transition_wave.count_04, 1);
        screen_transition_render.mode_24 = 6;
        draw_context_pop(0);
        break;
    }

    {
        ScreenTransitionWaveDrawWave *wave = &screen_transition_wave;
        wave->phase_10 += wave->speed_18;
        wave->phase2_14 += lbl_80348EDC * wave->speed_18;
        if (wave->phase_10 > lbl_80348EE0) {
            wave->phase_10 -= lbl_80348EE4;
        } else if (wave->phase_10 < lbl_80348EE8) {
            wave->phase_10 += lbl_80348EE4;
        }
        if (wave->phase2_14 > lbl_80348EE0) {
            wave->phase2_14 -= lbl_80348EE4;
        } else if (wave->phase2_14 < lbl_80348EE8) {
            wave->phase2_14 += lbl_80348EE4;
        }
    }
}
