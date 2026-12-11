typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#pragma fp_contract on

typedef union QuadEffectStepColor {
    u32 word;
    u8 bytes[4];
} QuadEffectStepColor;

/* Textured vertex handed to primitive_textured_strip_3d. */
typedef struct QuadEffectStepVertex {
    f32 position[3];
    f32 s;
    f32 t;
    QuadEffectStepColor color;
} QuadEffectStepVertex;

/* Untextured vertex handed to primitive_coloured_strip_3d. */
typedef struct QuadEffectStepColorVertex {
    f32 position[3];
    QuadEffectStepColor color;
} QuadEffectStepColorVertex;

typedef struct QuadEffectStepKeyVertex {
    f32 position[3];
    u32 color[4];
} QuadEffectStepKeyVertex;

typedef struct QuadEffectStepConfig {
    u8 pad_00[0x44];
    s32 refresh_44;
    u8 pad_48[0x04];
    s32 textured_4c;
    s32 triangles_50;
    s32 loop_54;
    s32 use_color_58;
    s32 use_alpha_5c;
    u32 brightness_mode_60;
    u32 brightness_64;
    u32 fade_in_68;
    u32 duration_6c;
    u32 fade_out_70;
    u32 delay_74;
    u32 blend_frames_78;
    s32 scroll_u_7c;
    s32 scroll_v_80;
    s32 scroll_u_end_84;
    s32 scroll_v_end_88;
    QuadEffectStepKeyVertex start[4];
    QuadEffectStepKeyVertex end[4];
    u8 pad_16c[0x20];
    void *frames_18c[2];
} QuadEffectStepConfig;

typedef struct QuadEffectStepHolder {
    u8 pad_00[0x10];
    QuadEffectStepConfig *config_10;
} QuadEffectStepHolder;

typedef struct QuadEffectStepRelation {
    u8 pad_000[0x1A0];
    s32 mode_1a0;
} QuadEffectStepRelation;

typedef struct QuadEffectStepData {
    u8 pad_00[0x24];
    u32 value_24;
} QuadEffectStepData;

typedef struct QuadEffectStepObject {
    u8 pad_000[0x1C];
    f32 fade_1c;
    u8 pad_020[0x0C];
    u32 value_2c;
    u8 pad_030[0xD0];
    void *texture_100;
    u8 pad_104[0xC4];
    QuadEffectStepHolder *holder_1c8;
    u8 pad_1cc[0x0C];
    QuadEffectStepRelation *relation_1d8;
    u8 pad_1dc[0x1E];
    s8 restart_1fa;
    s8 done_1fb;
    s16 frame_1fc;
    u8 pad_1fe[0x02];
    s16 delay_200;
    s16 blend_202;
    u8 pad_204[0x04];
    s16 scroll_u_208;
    s16 scroll_v_20a;
    s32 rotation_20c[3];
    s32 anim_frame_218;
    u8 pad_21c[0x18];
    u16 anim_delay_234;
    u8 pad_236[0x16];
    f32 position_24c[4];
    QuadEffectStepData *data_25c;
} QuadEffectStepObject;

typedef struct QuadEffectStepTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1a[0x0A];
    QuadEffectStepObject *owner_24;
} QuadEffectStepTask;

extern s32 effect_param_pairs_count(QuadEffectStepObject *object, s32 kind);
extern void effect_attach_update(QuadEffectStepObject *object, QuadEffectStepRelation *relation);
extern s32 script_actor_step(QuadEffectStepObject *object);
extern void effect_blend_mode_apply(QuadEffectStepData *data, s32 mode, u8 *shade);
extern void effect_object_resolve_placement(QuadEffectStepObject *object);
extern void *pair_table_second_word(void **frames, s32 frame, s32 count);
extern void *pair_table_first_word(void **frames, s32 frame, s32 count);
extern void *block_copy_words(void *destination, const void *source, u32 count);
extern void render_texture_select_list(void *texture);
extern void render_texture_bind_current_list(void *frame);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_current_translate(void *position);
extern void render_matrix_current_rotate_euler(void *rotation, s32 mode);
extern void draw_context_push(QuadEffectStepData *data);
extern void render_set_clamped_wrap(s32 mode);
extern void primitive_textured_strip_3d(void *vertices, s32 count, s32 matrix_id);
extern void primitive_coloured_strip_3d(void *vertices, s32 count, s32 matrix_id);
extern void draw_context_pop(s32 mode);
extern void render_matrix_pop(void);

void quad_effect_step(QuadEffectStepTask *task, QuadEffectStepObject *object)
{
    u8 shade;
    QuadEffectStepColorVertex plain[4];
    QuadEffectStepVertex vertices[4];
    QuadEffectStepConfig *config;
    QuadEffectStepVertex *second;
    QuadEffectStepVertex *third;
    QuadEffectStepVertex *fourth;
    QuadEffectStepData *data;
    void **frames;
    s32 count;
    QuadEffectStepRelation *relation;
    f32 blend;
    s32 frame;
    u32 fade_in;
    s16 scroll_v;
    s16 scroll_u;

    data = object->data_25c;
    config = object->holder_1c8->config_10;
    frames = config->frames_18c;
    count = effect_param_pairs_count(object, 0x62);
    relation = object->relation_1d8;
    if (config->blend_frames_78 != 0) {
        blend = (f32)object->blend_202 / (f32)config->blend_frames_78;
    }
    effect_attach_update(object, relation);
    script_actor_step(object);
    if (object->restart_1fa) {
        QuadEffectStepData *restart_data = object->data_25c;
        QuadEffectStepConfig *restart_config = object->holder_1c8->config_10;

        object->frame_1fc = 0;
        object->delay_200 = 0;
        object->blend_202 = 0;
        object->scroll_u_208 = 0;
        object->scroll_v_20a = 0;
        effect_blend_mode_apply(restart_data, restart_config->brightness_mode_60, &shade);
        restart_data->value_24 = object->value_2c;
        if (config->refresh_44 == 1) {
            effect_object_resolve_placement(object);
        }
        object->restart_1fa = 0;
    }
    if (config->refresh_44 <= 0) {
        effect_object_resolve_placement(object);
    }

    frame = object->frame_1fc;
    fade_in = config->fade_in_68;
    if (frame < fade_in) {
        object->fade_1c = 1.0f / fade_in * frame + -1.0f;
    } else if (frame == fade_in) {
        object->fade_1c = 0.0f;
    } else {
        u32 duration;
        u32 fade_out;

        fade_out = config->fade_out_70;
        duration = config->duration_6c;

        if (frame > duration - fade_out && duration != 0) {
            object->fade_1c = 1.0f / fade_out * (duration - frame) + -1.0f;
        } else if (frame == duration) {
            object->fade_1c = -1.0f;
        }
    }

    if (object->texture_100 != 0) {
        if (object->anim_delay_234 == 0 && object->anim_frame_218 < count) {
            ++object->anim_frame_218;
            if (object->anim_frame_218 == count && config->loop_54 == 1) {
                object->anim_frame_218 = 0;
            }
            if (object->anim_frame_218 < count) {
                object->anim_delay_234 = (u32)pair_table_second_word(frames, object->anim_frame_218, count) - 1;
            }
        } else if (object->anim_frame_218 != count) {
            --object->anim_delay_234;
        }
        if (object->anim_frame_218 == count && object->anim_frame_218 > 0) {
            object->anim_frame_218 = count - 1;
        }
    }

    block_copy_words(&vertices[0], &config->start[0], 3);
    second = &vertices[1];
    block_copy_words(second, &config->start[3], 3);
    third = &vertices[2];
    block_copy_words(third, &config->start[1], 3);
    fourth = &vertices[3];
    block_copy_words(fourth, &config->start[2], 3);

    if (config->use_alpha_5c != 0) {
        vertices[0].color.bytes[0] = config->start[0].color[0] > 0xFF ? 0xFF : config->start[0].color[0];
        second->color.bytes[0] = config->start[3].color[0] > 0xFF ? 0xFF : config->start[3].color[0];
        third->color.bytes[0] = config->start[1].color[0] > 0xFF ? 0xFF : config->start[1].color[0];
        fourth->color.bytes[0] = config->start[2].color[0] > 0xFF ? 0xFF : config->start[2].color[0];
        if (object->delay_200 >= (s16)config->delay_74 && object->blend_202 != 0) {
            vertices[0].color.bytes[0] =
                blend * (f32)((u8)config->end[0].color[0] - (u8)config->start[0].color[0]) +
                (f32)vertices[0].color.bytes[0];
            second->color.bytes[0] =
                blend * (f32)((u8)config->end[3].color[0] - (u8)config->start[3].color[0]) +
                (f32)second->color.bytes[0];
            third->color.bytes[0] =
                blend * (f32)((u8)config->end[1].color[0] - (u8)config->start[1].color[0]) +
                (f32)third->color.bytes[0];
            fourth->color.bytes[0] =
                blend * (f32)((u8)config->end[2].color[0] - (u8)config->start[2].color[0]) +
                (f32)fourth->color.bytes[0];
        }
    } else {
        vertices[0].color.bytes[0] = second->color.bytes[0] = third->color.bytes[0] =
            fourth->color.bytes[0] = 0xFF;
    }

    if (object->delay_200 >= (s16)config->delay_74 && object->blend_202 != 0) {
        vertices[0].position[0] =
            blend * (config->end[0].position[0] - config->start[0].position[0]) + vertices[0].position[0];
        vertices[0].position[1] =
            blend * (config->end[0].position[1] - config->start[0].position[1]) + vertices[0].position[1];
        vertices[0].position[2] =
            blend * (config->end[0].position[2] - config->start[0].position[2]) + vertices[0].position[2];
        second->position[0] =
            blend * (config->end[3].position[0] - config->start[3].position[0]) + second->position[0];
        second->position[1] =
            blend * (config->end[3].position[1] - config->start[3].position[1]) + second->position[1];
        second->position[2] =
            blend * (config->end[3].position[2] - config->start[3].position[2]) + second->position[2];
        third->position[0] =
            blend * (config->end[1].position[0] - config->start[1].position[0]) + third->position[0];
        third->position[1] =
            blend * (config->end[1].position[1] - config->start[1].position[1]) + third->position[1];
        third->position[2] =
            blend * (config->end[1].position[2] - config->start[1].position[2]) + third->position[2];
        fourth->position[0] =
            blend * (config->end[2].position[0] - config->start[2].position[0]) + fourth->position[0];
        fourth->position[1] =
            blend * (config->end[2].position[1] - config->start[2].position[1]) + fourth->position[1];
        fourth->position[2] =
            blend * (config->end[2].position[2] - config->start[2].position[2]) + fourth->position[2];
    }

    if (config->use_color_58 != 0) {
        vertices[0].color.bytes[1] = config->start[0].color[1];
        vertices[0].color.bytes[2] = config->start[0].color[2];
        vertices[0].color.bytes[3] = config->start[0].color[3];
        second->color.bytes[1] = config->start[3].color[1];
        second->color.bytes[2] = config->start[3].color[2];
        second->color.bytes[3] = config->start[3].color[3];
        third->color.bytes[1] = config->start[1].color[1];
        third->color.bytes[2] = config->start[1].color[2];
        third->color.bytes[3] = config->start[1].color[3];
        fourth->color.bytes[1] = config->start[2].color[1];
        fourth->color.bytes[2] = config->start[2].color[2];
        fourth->color.bytes[3] = config->start[2].color[3];
        if (object->delay_200 >= (s16)config->delay_74 && object->blend_202 != 0) {
            vertices[0].color.bytes[1] = blend * (f32)((u8)config->end[0].color[1] - vertices[0].color.bytes[1]) +
                                         (f32)vertices[0].color.bytes[1];
            vertices[0].color.bytes[2] = blend * (f32)((u8)config->end[0].color[2] - vertices[0].color.bytes[2]) +
                                         (f32)vertices[0].color.bytes[2];
            vertices[0].color.bytes[3] = blend * (f32)((u8)config->end[0].color[3] - vertices[0].color.bytes[3]) +
                                         (f32)vertices[0].color.bytes[3];
            second->color.bytes[1] = blend * (f32)((u8)config->end[3].color[1] - second->color.bytes[1]) +
                                         (f32)second->color.bytes[1];
            second->color.bytes[2] = blend * (f32)((u8)config->end[3].color[2] - second->color.bytes[2]) +
                                         (f32)second->color.bytes[2];
            second->color.bytes[3] = blend * (f32)((u8)config->end[3].color[3] - second->color.bytes[3]) +
                                         (f32)second->color.bytes[3];
            third->color.bytes[1] = blend * (f32)((u8)config->end[1].color[1] - third->color.bytes[1]) +
                                         (f32)third->color.bytes[1];
            third->color.bytes[2] = blend * (f32)((u8)config->end[1].color[2] - third->color.bytes[2]) +
                                         (f32)third->color.bytes[2];
            third->color.bytes[3] = blend * (f32)((u8)config->end[1].color[3] - third->color.bytes[3]) +
                                         (f32)third->color.bytes[3];
            fourth->color.bytes[1] = blend * (f32)((u8)config->end[2].color[1] - fourth->color.bytes[1]) +
                                         (f32)fourth->color.bytes[1];
            fourth->color.bytes[2] = blend * (f32)((u8)config->end[2].color[2] - fourth->color.bytes[2]) +
                                         (f32)fourth->color.bytes[2];
            fourth->color.bytes[3] = blend * (f32)((u8)config->end[2].color[3] - fourth->color.bytes[3]) +
                                         (f32)fourth->color.bytes[3];
        }
    } else {
        vertices[0].color.word |= 0xFFFFFFu;
        second->color.word |= 0xFFFFFFu;
        third->color.word |= 0xFFFFFFu;
        fourth->color.word |= 0xFFFFFFu;
    }

    vertices[0].color.bytes[0] = (f32)vertices[0].color.bytes[0] * (1.0f + object->fade_1c);
    second->color.bytes[0] = (f32)second->color.bytes[0] * (1.0f + object->fade_1c);
    third->color.bytes[0] = (f32)third->color.bytes[0] * (1.0f + object->fade_1c);
    fourth->color.bytes[0] = (f32)fourth->color.bytes[0] * (1.0f + object->fade_1c);
    if (config->brightness_mode_60 == 3) {
        vertices[0].color.bytes[1] = (f32)vertices[0].color.bytes[1] * (1.0f + object->fade_1c);
        vertices[0].color.bytes[2] = (f32)vertices[0].color.bytes[2] * (1.0f + object->fade_1c);
        vertices[0].color.bytes[3] = (f32)vertices[0].color.bytes[3] * (1.0f + object->fade_1c);
        second->color.bytes[1] = (f32)second->color.bytes[1] * (1.0f + object->fade_1c);
        second->color.bytes[2] = (f32)second->color.bytes[2] * (1.0f + object->fade_1c);
        second->color.bytes[3] = (f32)second->color.bytes[3] * (1.0f + object->fade_1c);
        third->color.bytes[1] = (f32)third->color.bytes[1] * (1.0f + object->fade_1c);
        third->color.bytes[2] = (f32)third->color.bytes[2] * (1.0f + object->fade_1c);
        third->color.bytes[3] = (f32)third->color.bytes[3] * (1.0f + object->fade_1c);
        fourth->color.bytes[1] = (f32)fourth->color.bytes[1] * (1.0f + object->fade_1c);
        fourth->color.bytes[2] = (f32)fourth->color.bytes[2] * (1.0f + object->fade_1c);
        fourth->color.bytes[3] = (f32)fourth->color.bytes[3] * (1.0f + object->fade_1c);
    } else if (config->brightness_mode_60 == 1) {
        f32 scale = 0.01f * config->brightness_64;

        if (scale > 1.0f) {
            scale = 1.0f;
        } else if (!scale) {
            scale = 0.5f;
        }
        vertices[0].color.bytes[0] = (f32)vertices[0].color.bytes[0] * scale;
        second->color.bytes[0] = (f32)second->color.bytes[0] * scale;
        third->color.bytes[0] = (f32)third->color.bytes[0] * scale;
        fourth->color.bytes[0] = (f32)fourth->color.bytes[0] * scale;
    }

    if (config->textured_4c != 0 && object->texture_100 != 0) {
        void *texture_frame = pair_table_first_word(frames, object->anim_frame_218, count);
        s16 scroll;
        f32 s1;
        f32 s0;
        f32 t0;
        f32 t1;

        render_texture_select_list(object->texture_100);
        render_texture_bind_current_list(texture_frame);
        scroll = object->scroll_u_208;
        if (scroll < 0) {
            s0 = scroll / 256.0f;
        } else {
            s0 = scroll / 255.0f;
        }
        s1 = 1.0f + s0;
        scroll = object->scroll_v_20a;
        if (scroll < 0) {
            t0 = -scroll / 256.0f;
        } else {
            t0 = -scroll / 255.0f;
        }
        t1 = 1.0f + t0;
        vertices[0].s = second->s = s0;
        third->s = fourth->s = s1;
        vertices[0].t = third->t = t0;
        second->t = fourth->t = t1;
        if ((object->relation_1d8 ? object->relation_1d8->mode_1a0 : 1) == 0) {
            render_matrix_push();
            light_bank1_to_view_space();
            light_bank2_to_view_space();
            render_matrix_current_translate(object->position_24c);
            render_matrix_current_rotate_euler(object->rotation_20c, 0);
            draw_context_push(data);
            render_set_clamped_wrap(0);
            if (config->triangles_50 != 0) {
                primitive_textured_strip_3d(vertices, 3, 1);
            } else {
                primitive_textured_strip_3d(vertices, 4, 1);
            }
            draw_context_pop(0);
            render_matrix_pop();
        }
    } else {
        block_copy_words(&plain[0], &vertices[0], 3);
        block_copy_words(&plain[1], second, 3);
        block_copy_words(&plain[2], third, 3);
        block_copy_words(&plain[3], fourth, 3);
        plain[0].color = vertices[0].color;
        plain[1].color = second->color;
        plain[2].color = third->color;
        plain[3].color = fourth->color;
        if ((object->relation_1d8 ? object->relation_1d8->mode_1a0 : 1) == 0) {
            render_matrix_push();
            light_bank1_to_view_space();
            light_bank2_to_view_space();
            render_matrix_current_translate(object->position_24c);
            render_matrix_current_rotate_euler(object->rotation_20c, 0);
            draw_context_push(data);
            render_set_clamped_wrap(0);
            if (config->triangles_50 != 0) {
                primitive_coloured_strip_3d(plain, 3, 1);
            } else {
                primitive_coloured_strip_3d(plain, 4, 1);
            }
            draw_context_pop(0);
            render_matrix_pop();
        }
    }

    scroll_u = config->scroll_u_7c;
    scroll_v = config->scroll_v_80;
    if (object->delay_200 >= (s16)config->delay_74 && object->blend_202 != 0) {
        scroll_u += (s16)(blend * (f32)((s16)config->scroll_u_end_84 - (s16)config->scroll_u_7c));
        scroll_v += (s16)(blend * (f32)((s16)config->scroll_v_end_88 - (s16)config->scroll_v_80));
    }
    object->scroll_u_208 += scroll_u;
    object->scroll_v_20a += scroll_v;
    if (object->scroll_u_208 < -0x100) {
        object->scroll_u_208 = 0xFF;
    } else if (object->scroll_u_208 > 0xFF) {
        object->scroll_u_208 = -0x100;
    }
    if (object->scroll_v_20a < -0x100) {
        object->scroll_v_20a = 0xFF;
    } else if (object->scroll_v_20a > 0xFF) {
        object->scroll_v_20a = -0x100;
    }

    if (object->frame_1fc >= config->duration_6c && config->duration_6c != 0) {
        object->frame_1fc = 0;
        task->owner_24->done_1fb = 1;
        task->state_19 = 1;
    } else {
        if ((object->frame_1fc < config->fade_in_68 && config->duration_6c == 0) || config->duration_6c != 0) {
            object->frame_1fc++;
        }
        if (object->delay_200 < config->delay_74) {
            object->delay_200++;
        } else if (object->blend_202 < config->blend_frames_78) {
            object->blend_202++;
        }
    }
}
