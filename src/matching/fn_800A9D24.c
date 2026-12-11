typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#pragma fp_contract on

typedef struct FullscreenQuadEffectTaskKeyVertex {
    f32 s;
    f32 t;
    u32 color[3];
} FullscreenQuadEffectTaskKeyVertex;

typedef struct FullscreenQuadEffectTaskConfig {
    u32 count_00;
    u8 pad_04[0x10];
    u32 flags_14;
    u32 draw_flags_18;
    u8 pad_1c[0x08];
    u32 use_texture_24;
    u32 default_uv_28;
    u32 uv_mode_2c;
    u32 brightness_mode_30;
    u32 loop_34;
    u32 alpha_38;
    u32 use_color_3c;
    u32 fade_in_40;
    u32 duration_44;
    u32 fade_out_48;
    s32 scroll_u_4c;
    s32 scroll_v_50;
    u32 depth_54;
    FullscreenQuadEffectTaskKeyVertex start[4];
    u32 delay_a8;
    u32 blend_frames_ac;
    s32 scroll_u_end_b0;
    s32 scroll_v_end_b4;
    FullscreenQuadEffectTaskKeyVertex end[4];
} FullscreenQuadEffectTaskConfig;

typedef struct FullscreenQuadEffectTaskHolder {
    u8 pad_00[0x10];
    FullscreenQuadEffectTaskConfig *config_10;
} FullscreenQuadEffectTaskHolder;

typedef struct FullscreenQuadEffectTaskRelation {
    u8 pad_000[0x1A0];
    s32 mode_1a0;
} FullscreenQuadEffectTaskRelation;

typedef struct FullscreenQuadEffectTaskModelInner {
    u8 pad_00[0x08];
    void *field_08;
} FullscreenQuadEffectTaskModelInner;

typedef struct FullscreenQuadEffectTaskModel {
    FullscreenQuadEffectTaskModelInner *inner_00;
} FullscreenQuadEffectTaskModel;

typedef struct FullscreenQuadEffectTaskVertex {
    f32 s;
    f32 t;
    u8 color[4];
} FullscreenQuadEffectTaskVertex;

typedef struct FullscreenQuadEffectTaskData {
    u8 pad_00[0x08];
    u16 frame_08;
    u8 alpha_0a;
    u8 pad_0b;
    FullscreenQuadEffectTaskVertex vertices[4];
    s16 scroll_u_3c;
    s16 scroll_v_3e;
    FullscreenQuadEffectTaskModel *texture_40;
} FullscreenQuadEffectTaskData;

typedef struct FullscreenQuadEffectTaskContext {
    u8 pad_00[0x24];
    u32 value_24;
    u8 pad_28[0x04];
} FullscreenQuadEffectTaskContext;

typedef struct FullscreenQuadEffectTaskOwner {
    u8 pad_000[0x1C];
    f32 fade_1c;
    u8 pad_020[0x0C];
    u32 value_2c;
    u8 pad_030[0xD0];
    FullscreenQuadEffectTaskModel *texture_100;
    u8 pad_104[0x6C];
    s16 field_170;
    s16 field_172;
    u8 pad_174[0x02];
    u16 draw_176;
    u8 pad_178[0x50];
    FullscreenQuadEffectTaskHolder *holder_1c8;
    u8 pad_1cc[0x0C];
    FullscreenQuadEffectTaskRelation *relation_1d8;
    u8 pad_1dc[0x1E];
    s8 restart_1fa;
    u8 done_1fb;
    s16 frame_1fc;
    u8 pad_1fe[0x02];
    s16 delay_200;
    s16 blend_202;
    s16 field_204;
    s16 field_206;
    s16 scroll_u_208;
    s16 scroll_v_20a;
    u8 pad_20c[0x0C];
    s32 anim_frame_218;
    u8 pad_21c[0x12];
    s16 field_22e;
    u8 pad_230[0x02];
    s16 field_232;
    u16 anim_delay_234;
    u8 pad_236[0x26];
    FullscreenQuadEffectTaskData *data_25c;
    u32 field_260;
    u32 field_264;
    u8 pad_268[0x04];
    u8 field_26c;
} FullscreenQuadEffectTaskOwner;

typedef struct FullscreenQuadEffectTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a;
    u8 kind_1b;
    u8 pad_1c[0x04];
    f32 depth_20;
    FullscreenQuadEffectTaskOwner *owner_24;
} FullscreenQuadEffectTaskTask;

extern s32 party_route[];

extern void effect_callback0_empty(void);
extern void particle_emitter_callback13(void);
extern void *arena_allocate_counted_list0(u32 count, u32 size);
extern FullscreenQuadEffectTaskModel *object_texture_list(FullscreenQuadEffectTaskOwner *owner);
extern void *texture_cache_register_list(FullscreenQuadEffectTaskModel *model);
extern void actor_script_state_create(FullscreenQuadEffectTaskTask *task);
extern void script_handler_install(FullscreenQuadEffectTaskOwner *owner, s32 route, void *callback);
extern s32 script_actor_step(FullscreenQuadEffectTaskOwner *owner);
extern s32 effect_param_pairs_count(FullscreenQuadEffectTaskOwner *owner, s32 type);
extern void *effect_parameter_address(FullscreenQuadEffectTaskOwner *owner, s32 type);
extern void *pair_table_second_word(void *frames, s32 frame, s32 count);
extern void *pair_table_first_word(void *frames, s32 frame, s32 count);
extern void draw_context_init_default(FullscreenQuadEffectTaskContext *context);
extern void effect_blend_mode_apply(FullscreenQuadEffectTaskContext *context, s32 mode, u8 *shade);
extern s32 draw_context_push(FullscreenQuadEffectTaskContext *context);
extern void render_set_clamped_wrap(s32 value);
extern void effect_quad_draw_fullscreen(f32 depth, FullscreenQuadEffectTaskData *data, s32 triangle, s32 flags, s32 masked);
extern void draw_context_pop(s32 value);
extern void actor_script_state_free(FullscreenQuadEffectTaskOwner *owner);
extern void texture_cache_release_list(FullscreenQuadEffectTaskModel *model, s32 mode);
extern void arena_free_list0(void *data);
extern void route_task_release(FullscreenQuadEffectTaskTask *task);

static inline void fn_800A9D24_restart(FullscreenQuadEffectTaskOwner *owner)
{
    owner->done_1fb = 0;
    owner->restart_1fa = 1;
    owner->field_232 = 0;
    owner->field_22e = 0;
    owner->field_206 = 0;
    owner->field_204 = 0;
    owner->blend_202 = 0;
    owner->delay_200 = 0;
    owner->scroll_v_20a = 0;
    owner->scroll_u_208 = 0;
    owner->anim_frame_218 = 0;
    owner->frame_1fc = 0;
}

void fullscreen_quad_effect_task(FullscreenQuadEffectTaskTask *task)
{
    FullscreenQuadEffectTaskOwner *owner;
    FullscreenQuadEffectTaskData *data;

    owner = task->owner_24;
    owner->field_172 = 0;
    owner->field_170 = 0;
    if (task->flags_18 & 0x20) {
        task->state_19 = 0xFF;
    }
    switch (task->state_19) {
    case 0:
        task->kind_1b = 0xFA;
        owner->field_26c = 1;
        if (owner->holder_1c8->config_10->count_00 < 0x42) {
            task->state_19 = 4;
            break;
        }
        fn_800A9D24_restart(owner);
        owner->data_25c = arena_allocate_counted_list0(1, 0x44);
        owner->texture_100 = object_texture_list(owner);
        if (owner->texture_100 != 0) {
            texture_cache_register_list(owner->texture_100);
        }
        actor_script_state_create(task);
        script_handler_install(owner, 0, effect_callback0_empty);
        script_handler_install(owner, 0xD, particle_emitter_callback13);
        if (owner->relation_1d8 != 0) {
            owner->relation_1d8->mode_1a0 = 0;
        }
        task->depth_20 = -0.03125f * owner->holder_1c8->config_10->depth_54 + -1.5f;
        task->state_19 = 1;
    case 1:
        script_actor_step(owner);
        break;
    case 2: {
        u8 shade;
        FullscreenQuadEffectTaskContext context;
        f32 depth;
        s32 triangle;
        s16 scroll_u;
        s16 scroll_v;

        data = owner->data_25c;
        if (owner->restart_1fa == 1) {
            fn_800A9D24_restart(owner);
            owner->restart_1fa = 0;
        }
        {
            s32 frame = owner->frame_1fc;
            FullscreenQuadEffectTaskConfig *config = owner->holder_1c8->config_10;
            u32 fade_in = config->fade_in_40;

            if (frame < fade_in) {
                owner->fade_1c = 1.0f / fade_in * frame + -1.0f;
            } else if (frame == fade_in) {
                owner->fade_1c = 0.0f;
            } else {
                u32 duration;
                u32 fade_out;

                fade_out = config->fade_out_48;
                duration = config->duration_44;
                if (frame > duration - fade_out && duration != 0) {
                    owner->fade_1c = 1.0f / fade_out * (duration - frame) + -1.0f;
                } else if (frame == duration) {
                    owner->fade_1c = -1.0f;
                }
            }
        }
        if (owner->texture_100 != 0) {
            if (owner->anim_delay_234 == 0 && owner->anim_frame_218 < effect_param_pairs_count(owner, 0x41)) {
                owner->anim_frame_218++;
                if (owner->anim_frame_218 == effect_param_pairs_count(owner, 0x41) &&
                    owner->holder_1c8->config_10->loop_34 == 1) {
                    owner->anim_frame_218 = 0;
                }
                if (owner->anim_frame_218 < effect_param_pairs_count(owner, 0x41)) {
                    owner->anim_delay_234 = (u32)pair_table_second_word(effect_parameter_address(owner, 0x41), owner->anim_frame_218,
                                                             effect_param_pairs_count(owner, 0x41)) - 1;
                }
            } else if (owner->anim_frame_218 != effect_param_pairs_count(owner, 0x41)) {
                owner->anim_delay_234--;
            }
            if (owner->anim_frame_218 == effect_param_pairs_count(owner, 0x41) && owner->anim_frame_218 > 0) {
                owner->anim_frame_218 = effect_param_pairs_count(owner, 0x41) - 1;
            }
        }

        if (owner->holder_1c8->config_10->default_uv_28 == 1) {
            data->vertices[0].s = 0.0f;
            data->vertices[0].t = 0.0f;
            data->vertices[1].s = 640.0f;
            data->vertices[1].t = 0.0f;
            data->vertices[2].s = 640.0f;
            data->vertices[2].t = 480.0f;
            data->vertices[3].s = 0.0f;
            data->vertices[3].t = 480.0f;
        } else {
            data->vertices[0].s = owner->holder_1c8->config_10->start[0].s;
            data->vertices[0].t = owner->holder_1c8->config_10->start[0].t;
            data->vertices[1].s = owner->holder_1c8->config_10->start[1].s;
            data->vertices[1].t = owner->holder_1c8->config_10->start[1].t;
            data->vertices[2].s = owner->holder_1c8->config_10->start[2].s;
            data->vertices[2].t = owner->holder_1c8->config_10->start[2].t;
            data->vertices[3].s = owner->holder_1c8->config_10->start[3].s;
            data->vertices[3].t = owner->holder_1c8->config_10->start[3].t;
            if (owner->delay_200 >= (s16)owner->holder_1c8->config_10->delay_a8 && owner->blend_202 != 0) {
                data->vertices[0].s = (f32)owner->blend_202 *
                                          ((owner->holder_1c8->config_10->end[0].s - owner->holder_1c8->config_10->start[0].s) /
                                           (f32)owner->holder_1c8->config_10->blend_frames_ac) +
                                      data->vertices[0].s;
                data->vertices[0].t = (f32)owner->blend_202 *
                                          ((owner->holder_1c8->config_10->end[0].t - owner->holder_1c8->config_10->start[0].t) /
                                           (f32)owner->holder_1c8->config_10->blend_frames_ac) +
                                      data->vertices[0].t;
                data->vertices[1].s = (f32)owner->blend_202 *
                                          ((owner->holder_1c8->config_10->end[1].s - owner->holder_1c8->config_10->start[1].s) /
                                           (f32)owner->holder_1c8->config_10->blend_frames_ac) +
                                      data->vertices[1].s;
                data->vertices[1].t = (f32)owner->blend_202 *
                                          ((owner->holder_1c8->config_10->end[1].t - owner->holder_1c8->config_10->start[1].t) /
                                           (f32)owner->holder_1c8->config_10->blend_frames_ac) +
                                      data->vertices[1].t;
                data->vertices[2].s = (f32)owner->blend_202 *
                                          ((owner->holder_1c8->config_10->end[2].s - owner->holder_1c8->config_10->start[2].s) /
                                           (f32)owner->holder_1c8->config_10->blend_frames_ac) +
                                      data->vertices[2].s;
                data->vertices[2].t = (f32)owner->blend_202 *
                                          ((owner->holder_1c8->config_10->end[2].t - owner->holder_1c8->config_10->start[2].t) /
                                           (f32)owner->holder_1c8->config_10->blend_frames_ac) +
                                      data->vertices[2].t;
                data->vertices[3].s = (f32)owner->blend_202 *
                                          ((owner->holder_1c8->config_10->end[3].s - owner->holder_1c8->config_10->start[3].s) /
                                           (f32)owner->holder_1c8->config_10->blend_frames_ac) +
                                      data->vertices[3].s;
                data->vertices[3].t = (f32)owner->blend_202 *
                                          ((owner->holder_1c8->config_10->end[3].t - owner->holder_1c8->config_10->start[3].t) /
                                           (f32)owner->holder_1c8->config_10->blend_frames_ac) +
                                      data->vertices[3].t;
            }
        }
        if (owner->holder_1c8->config_10->uv_mode_2c == 2) {
            data->vertices[1].s = data->vertices[2].s;
            data->vertices[1].t = data->vertices[0].t;
            data->vertices[3].s = data->vertices[0].s;
            data->vertices[3].t = data->vertices[2].t;
        }
        data->vertices[0].s = 1.1f * (data->vertices[0].s - 320.0f) + 320.0f;
        data->vertices[1].s = 1.1f * (data->vertices[1].s - 320.0f) + 320.0f;
        data->vertices[2].s = 1.1f * (data->vertices[2].s - 320.0f) + 320.0f;
        data->vertices[3].s = 1.1f * (data->vertices[3].s - 320.0f) + 320.0f;

        if (owner->holder_1c8->config_10->use_color_3c == 1) {
            data->vertices[0].color[1] = owner->holder_1c8->config_10->start[0].color[0];
            data->vertices[0].color[2] = owner->holder_1c8->config_10->start[0].color[1];
            data->vertices[0].color[3] = owner->holder_1c8->config_10->start[0].color[2];
            data->vertices[1].color[1] = owner->holder_1c8->config_10->start[1].color[0];
            data->vertices[1].color[2] = owner->holder_1c8->config_10->start[1].color[1];
            data->vertices[1].color[3] = owner->holder_1c8->config_10->start[1].color[2];
            data->vertices[2].color[1] = owner->holder_1c8->config_10->start[2].color[0];
            data->vertices[2].color[2] = owner->holder_1c8->config_10->start[2].color[1];
            data->vertices[2].color[3] = owner->holder_1c8->config_10->start[2].color[2];
            data->vertices[3].color[1] = owner->holder_1c8->config_10->start[3].color[0];
            data->vertices[3].color[2] = owner->holder_1c8->config_10->start[3].color[1];
            data->vertices[3].color[3] = owner->holder_1c8->config_10->start[3].color[2];
            if (owner->delay_200 >= (s16)owner->holder_1c8->config_10->delay_a8 && owner->blend_202 != 0) {
                data->vertices[0].color[1] =
                    (f32)owner->blend_202 *
                        ((f32)((u8)owner->holder_1c8->config_10->end[0].color[0] - (u8)owner->holder_1c8->config_10->start[0].color[0]) /
                         (f32)owner->holder_1c8->config_10->blend_frames_ac) +
                    (f32)data->vertices[0].color[1];
                data->vertices[0].color[2] =
                    (f32)owner->blend_202 *
                        ((f32)((u8)owner->holder_1c8->config_10->end[0].color[1] - (u8)owner->holder_1c8->config_10->start[0].color[1]) /
                         (f32)owner->holder_1c8->config_10->blend_frames_ac) +
                    (f32)data->vertices[0].color[2];
                data->vertices[0].color[3] =
                    (f32)owner->blend_202 *
                        ((f32)((u8)owner->holder_1c8->config_10->end[0].color[2] - (u8)owner->holder_1c8->config_10->start[0].color[2]) /
                         (f32)owner->holder_1c8->config_10->blend_frames_ac) +
                    (f32)data->vertices[0].color[3];
                data->vertices[1].color[1] =
                    (f32)owner->blend_202 *
                        ((f32)((u8)owner->holder_1c8->config_10->end[1].color[0] - (u8)owner->holder_1c8->config_10->start[1].color[0]) /
                         (f32)owner->holder_1c8->config_10->blend_frames_ac) +
                    (f32)data->vertices[1].color[1];
                data->vertices[1].color[2] =
                    (f32)owner->blend_202 *
                        ((f32)((u8)owner->holder_1c8->config_10->end[1].color[1] - (u8)owner->holder_1c8->config_10->start[1].color[1]) /
                         (f32)owner->holder_1c8->config_10->blend_frames_ac) +
                    (f32)data->vertices[1].color[2];
                data->vertices[1].color[3] =
                    (f32)owner->blend_202 *
                        ((f32)((u8)owner->holder_1c8->config_10->end[1].color[2] - (u8)owner->holder_1c8->config_10->start[1].color[2]) /
                         (f32)owner->holder_1c8->config_10->blend_frames_ac) +
                    (f32)data->vertices[1].color[3];
                data->vertices[2].color[1] =
                    (f32)owner->blend_202 *
                        ((f32)((u8)owner->holder_1c8->config_10->end[2].color[0] - (u8)owner->holder_1c8->config_10->start[2].color[0]) /
                         (f32)owner->holder_1c8->config_10->blend_frames_ac) +
                    (f32)data->vertices[2].color[1];
                data->vertices[2].color[2] =
                    (f32)owner->blend_202 *
                        ((f32)((u8)owner->holder_1c8->config_10->end[2].color[1] - (u8)owner->holder_1c8->config_10->start[2].color[1]) /
                         (f32)owner->holder_1c8->config_10->blend_frames_ac) +
                    (f32)data->vertices[2].color[2];
                data->vertices[2].color[3] =
                    (f32)owner->blend_202 *
                        ((f32)((u8)owner->holder_1c8->config_10->end[2].color[2] - (u8)owner->holder_1c8->config_10->start[2].color[2]) /
                         (f32)owner->holder_1c8->config_10->blend_frames_ac) +
                    (f32)data->vertices[2].color[3];
                data->vertices[3].color[1] =
                    (f32)owner->blend_202 *
                        ((f32)((u8)owner->holder_1c8->config_10->end[3].color[0] - (u8)owner->holder_1c8->config_10->start[3].color[0]) /
                         (f32)owner->holder_1c8->config_10->blend_frames_ac) +
                    (f32)data->vertices[3].color[1];
                data->vertices[3].color[2] =
                    (f32)owner->blend_202 *
                        ((f32)((u8)owner->holder_1c8->config_10->end[3].color[1] - (u8)owner->holder_1c8->config_10->start[3].color[1]) /
                         (f32)owner->holder_1c8->config_10->blend_frames_ac) +
                    (f32)data->vertices[3].color[2];
                data->vertices[3].color[3] =
                    (f32)owner->blend_202 *
                        ((f32)((u8)owner->holder_1c8->config_10->end[3].color[2] - (u8)owner->holder_1c8->config_10->start[3].color[2]) /
                         (f32)owner->holder_1c8->config_10->blend_frames_ac) +
                    (f32)data->vertices[3].color[3];
            }
        } else {
            data->vertices[0].color[1] = data->vertices[0].color[2] = data->vertices[0].color[3] = 0xFF;
            data->vertices[1].color[1] = data->vertices[1].color[2] = data->vertices[1].color[3] = 0xFF;
            data->vertices[2].color[1] = data->vertices[2].color[2] = data->vertices[2].color[3] = 0xFF;
            data->vertices[3].color[1] = data->vertices[3].color[2] = data->vertices[3].color[3] = 0xFF;
        }
        data->vertices[0].color[0] = data->vertices[1].color[0] = data->vertices[2].color[0] =
            data->vertices[3].color[0] = 255.0f * (1.0f + owner->fade_1c);
        {
            s32 i;

            for (i = 0; i < 4; i++) {
                if (owner->holder_1c8->config_10->brightness_mode_30 == 3) {
                    data->vertices[i].color[1] = (f32)data->vertices[i].color[1] * (1.0f + owner->fade_1c);
                    data->vertices[i].color[2] = (f32)data->vertices[i].color[2] * (1.0f + owner->fade_1c);
                    data->vertices[i].color[3] = (f32)data->vertices[i].color[3] * (1.0f + owner->fade_1c);
                }
            }
        }
        if (owner->holder_1c8->config_10->use_texture_24 == 1) {
            data->texture_40 = owner->texture_100;
        } else {
            data->texture_40 = 0;
        }
        data->frame_08 = (u32)pair_table_first_word(effect_parameter_address(owner, 0x41), owner->anim_frame_218, effect_param_pairs_count(owner, 0x41));
        data->scroll_u_3c = owner->scroll_u_208;
        {
            FullscreenQuadEffectTaskConfig *config = owner->holder_1c8->config_10;
            u32 flags;

            if ((s32)config->count_00 > 4) {
                flags = config->flags_14;
            } else {
                flags = 0;
            }
            data->scroll_v_3e = (flags & 4) ? -2 : owner->scroll_v_20a;
        }
        data->alpha_0a = owner->holder_1c8->config_10->alpha_38;
        if (data->alpha_0a > 100) {
            data->alpha_0a = 100;
        }
        data->alpha_0a = 255.0f * ((f32)data->alpha_0a / 100.0f);
        shade = data->alpha_0a;
        draw_context_init_default(&context);
        effect_blend_mode_apply(&context, owner->holder_1c8->config_10->brightness_mode_30, &shade);
        data->alpha_0a = shade;
        context.value_24 = owner->value_2c;
        depth = -0.03125f * owner->holder_1c8->config_10->depth_54 + -1.5f;
        if (depth < -2.0f) {
            depth = -2.0f;
        }
        triangle = owner->holder_1c8->config_10->uv_mode_2c == 1;
        if ((owner->relation_1d8 ? owner->relation_1d8->mode_1a0 : 1) == 0) {
            u32 draw_flags;

            draw_context_push(&context);
            render_set_clamped_wrap(0);
            draw_flags = owner->holder_1c8->config_10->draw_flags_18;
            if (draw_flags & 0x80000) {
                owner->draw_176 = draw_flags;
                effect_quad_draw_fullscreen(depth, data, triangle, owner->draw_176, 1);
            } else {
                s32 direct = 0;

                if (party_route[1] >= 500 && party_route[1] < 600) {
                    direct = 1;
                }
                if (direct ? 1 : 0) {
                    u16 saved = owner->draw_176;

                    owner->draw_176 = saved | 0x5000;
                    effect_quad_draw_fullscreen(depth, data, triangle, owner->draw_176, 1);
                    owner->draw_176 = saved;
                } else {
                    effect_quad_draw_fullscreen(depth, data, triangle, owner->draw_176, 0);
                }
            }
            draw_context_pop(0);
        }
        script_actor_step(owner);
        scroll_u = owner->holder_1c8->config_10->scroll_u_4c;
        scroll_v = owner->holder_1c8->config_10->scroll_v_50;
        if (owner->delay_200 >= (s16)owner->holder_1c8->config_10->delay_a8 && owner->blend_202 != 0) {
            scroll_u = (f32)owner->blend_202 *
                           ((f32)((s16)owner->holder_1c8->config_10->scroll_u_end_b0 - (s16)owner->holder_1c8->config_10->scroll_u_4c) / (f32)owner->holder_1c8->config_10->blend_frames_ac) +
                       (f32)scroll_u;
            scroll_v = (f32)owner->blend_202 *
                           ((f32)((s16)owner->holder_1c8->config_10->scroll_v_end_b4 - (s16)owner->holder_1c8->config_10->scroll_v_50) / (f32)owner->holder_1c8->config_10->blend_frames_ac) +
                       (f32)scroll_v;
        }
        owner->scroll_u_208 += scroll_u;
        owner->scroll_v_20a += scroll_v;
        if (owner->scroll_u_208 < -0x100) {
            owner->scroll_u_208 += 0x200;
        }
        if (owner->scroll_u_208 > 0xFF) {
            owner->scroll_u_208 -= 0x200;
        }
        if (owner->scroll_v_20a < -0x100) {
            owner->scroll_v_20a += 0x200;
        }
        if (owner->scroll_v_20a > 0xFF) {
            owner->scroll_v_20a -= 0x200;
        }
        if (owner->frame_1fc >= owner->holder_1c8->config_10->duration_44 && owner->holder_1c8->config_10->duration_44 != 0) {
            owner->frame_1fc = 0;
            owner->restart_1fa = 1;
            task->state_19 = 1;
        } else if ((owner->frame_1fc < owner->holder_1c8->config_10->fade_in_40 && owner->holder_1c8->config_10->duration_44 == 0) ||
                   owner->holder_1c8->config_10->duration_44 != 0) {
            owner->frame_1fc++;
        }
        if (owner->delay_200 < owner->holder_1c8->config_10->delay_a8) {
            owner->delay_200++;
        } else if (owner->blend_202 < owner->holder_1c8->config_10->blend_frames_ac) {
            owner->blend_202++;
        }
        break;
    }
    case 3:
    case 0xFF:
        data = owner->data_25c;
        actor_script_state_free(owner);
        if (owner->texture_100 != 0 && owner->texture_100->inner_00->field_08 != 0) {
            texture_cache_release_list(owner->texture_100, 0);
        }
        if (data != 0) {
            arena_free_list0(data);
        }
        owner->field_264 = 0;
        owner->field_260 = 0;
        owner->data_25c = 0;
        route_task_release(task);
        break;
    case 4:
        if (owner->holder_1c8->config_10->count_00 >= 0x42) {
            task->state_19 = 0;
        }
        break;
     case 254:
        break;
    }
}
