typedef float f32;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleTextureFlashTaskConfig {
    u8 pad_00[8];
    u32 model_08;
    u8 pad_0C[4];
    u32 flags_10;
    s16 start_14;
    s16 end_16;
    s16 fade_in_start_18;
    s16 fade_in_1A;
    s16 fade_out_1C;
    u8 pad_1E[0x100];
    s16 transform_start_11E;
    s16 transform_end_120;
    u8 blue_122;
    u8 green_123;
    u8 red_124;
    u8 pad_125[3];
} BattleTextureFlashTaskConfig;

typedef struct BattleTextureFlashTaskState {
    s16 frame_00;
    s16 counter_02;
    u8 pad_04[4];
    f32 opacity_08;
    s16 transform_0C;
    u8 pad_0E[2];
    s32 flags_10;
    BattleTextureFlashTaskConfig *config_14;
    BattleTextureFlashTaskConfig *copy_18;
} BattleTextureFlashTaskState;

typedef struct BattleTextureFlashTaskPayload {
    u8 pad_00[8];
    void *resource_08;
    u8 pad_0C[0x40];
    BattleTextureFlashTaskState *state_4C;
    s32 model_50;
    s32 marker_54;
} BattleTextureFlashTaskPayload;

typedef struct BattleTextureFlashTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 phase_19;
    u8 pad_1A[0xA];
    BattleTextureFlashTaskPayload *payload_24;
} BattleTextureFlashTaskTask;

typedef struct BattleTextureFlashTaskGlobals {
    u8 pad_00[0x6C];
    u32 flags_6C;
    u8 pad_70[0x154];
    s32 count_1C4;
} BattleTextureFlashTaskGlobals;

typedef struct BattleTextureFlashTaskQuad {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 texture;
    u8 pad_0A[6];
    u8 color0[4];
    u8 color1[4];
    u8 color2[4];
    u8 color3[4];
    s16 u0;
    s16 v0;
    s16 u1;
    s16 v1;
    s16 u2;
    s16 v2;
    s16 u3;
    s16 v3;
    void *resource;
} BattleTextureFlashTaskQuad;

typedef struct BattleTextureFlashTaskRenderState {
    u32 values[10];
} BattleTextureFlashTaskRenderState;

extern BattleTextureFlashTaskGlobals battle_state;
extern const f32 lbl_80348698;
extern const f32 lbl_8034869C;
extern const f32 lbl_803486A4;

extern void battle_mld_add_reference(u32 model);
extern void battle_mld_file_id_release(u32 model);
extern s16 battle_effect_keyframe_value(s16 counter, void *table, s16 start, s16 end);
extern void draw_context_init_default(BattleTextureFlashTaskRenderState *render);
extern s32 draw_context_push(BattleTextureFlashTaskRenderState *render);
extern void draw_context_pop(void *arg);
extern void battle_render_set_blend_from_flags(s32 arg);
extern s32 battle_render_get_submit_flags(void);
extern void battle_render_set_submit_flags(s32 mode);
extern void battle_draw_quad(BattleTextureFlashTaskQuad *quad);
extern void arena_free_list0_clone(void *block);
extern void battle_command_task_abort_check(BattleTextureFlashTaskConfig *config, u8 *phase);
extern void arena_allocate_filled(BattleTextureFlashTaskConfig **slot, s32 size, s32 align);
extern void sound_effect_play(s32 first, s32 second, s32 third);

void battle_texture_flash_task(BattleTextureFlashTaskTask *task)
{
    BattleTextureFlashTaskPayload *payload = task->payload_24;
    BattleTextureFlashTaskState *state = payload->state_4C;
    BattleTextureFlashTaskConfig *copy;
    BattleTextureFlashTaskConfig *config;
    BattleTextureFlashTaskRenderState render;
    BattleTextureFlashTaskQuad quad;
    s32 saved;

    copy = state->copy_18;
    if (copy != 0) {
        config = copy;
    } else {
        config = state->config_14;
    }

    switch (task->phase_19) {
    case 0:
        battle_mld_add_reference(state->config_14->model_08);
        task->payload_24->model_50 = state->config_14->model_08;
        task->payload_24->marker_54 = -1;
        if (state->config_14->flags_10 & 0x8000) {
            arena_allocate_filled(&state->copy_18, 0x128, 0);
            *state->copy_18 = *state->config_14;
        }
        task->phase_19 = 1;
    case 1:
        if (state->frame_00 < config->start_14) {
            break;
        }
        if (state->frame_00 >= config->fade_in_start_18) {
            if (config->fade_in_1A != 0) {
                state->opacity_08 = lbl_80348698 + lbl_8034869C / (f32)config->fade_in_1A;
            } else {
                state->opacity_08 = lbl_80348698;
            }
        } else {
            state->opacity_08 = lbl_80348698;
        }
        task->phase_19 = 2;
        if ((config->flags_10 & 0x8000) && !(config->flags_10 & 0x80000)) {
            sound_effect_play(4, 1, 0x1E);
        }
    case 2:
        if (state->frame_00 >= config->fade_in_start_18 &&
            state->opacity_08 < 0.0f &&
            state->frame_00 < config->end_16) {
            state->opacity_08 += 1.0f / (f32)config->fade_in_1A;
            if (state->opacity_08 > 0.0f) {
                state->opacity_08 = 0.0f;
            }
        }
        if (config->flags_10 & 0x8000) {
            if (state->flags_10 == 0 && (battle_state.flags_6C & 0x1000000)) {
                state->flags_10 = 1;
            }
        } else {
            state->flags_10 = 1;
        }
        if (state->flags_10 != 0 && state->frame_00 >= config->end_16 &&
            config->start_14 < config->end_16) {
            if (config->fade_out_1C != 0) {
                state->opacity_08 -= 1.0f / (f32)config->fade_out_1C;
                if (state->opacity_08 <= -1.0f) {
                    state->opacity_08 = -1.0f;
                    task->phase_19 = 0xFA;
                }
            } else {
                task->phase_19 = 0xFA;
            }
        }
        state->transform_0C = battle_effect_keyframe_value(state->counter_02, (u8 *)config + 0x1E,
                                          config->transform_start_11E,
                                          config->transform_end_120);
        draw_context_init_default(&render);
        if (config->flags_10 & 0x20000000) {
            render.values[7] = 8;
            render.values[8] = 10;
        }
        if (draw_context_push(&render) != 0) {
            quad.x0 = 0;
            quad.y0 = 0;
            quad.x1 = 0x280;
            quad.y1 = 0x1E0;
            if (config->flags_10 & 0x200000) {
                quad.resource = 0;
                state->transform_0C = 0;
            } else {
                quad.resource = payload->resource_08;
                if (state->transform_0C < 0) {
                    state->transform_0C = 0;
                }
            }
            quad.texture = state->transform_0C;
            quad.color0[0] = (s32)(lbl_803486A4 * state->opacity_08) + 0xFF;
            quad.color0[1] = config->red_124;
            quad.color0[2] = config->green_123;
            quad.color0[3] = config->blue_122;
            quad.color1[0] = (s32)(lbl_803486A4 * state->opacity_08) + 0xFF;
            quad.color1[1] = config->red_124;
            quad.color1[2] = config->green_123;
            quad.color1[3] = config->blue_122;
            quad.color2[0] = (s32)(lbl_803486A4 * state->opacity_08) + 0xFF;
            quad.color2[1] = config->red_124;
            quad.color2[2] = config->green_123;
            quad.color2[3] = config->blue_122;
            quad.color3[0] = (s32)(lbl_803486A4 * state->opacity_08) + 0xFF;
            quad.color3[1] = config->red_124;
            quad.color3[2] = config->green_123;
            quad.color3[3] = config->blue_122;
            quad.u0 = 0;
            quad.v0 = 0;
            quad.u1 = 0xFF;
            quad.v1 = 0;
            quad.u2 = 0xFF;
            quad.v2 = 0xFF;
            quad.u3 = 0;
            quad.v3 = 0xFF;
            saved = battle_render_get_submit_flags();
            battle_render_set_submit_flags(0x5000);
            battle_draw_quad(&quad);
            battle_render_set_submit_flags(saved);
            draw_context_pop(0);
        }
        state->counter_02++;
        break;
    case 0xF9:
    case 0xFA:
        if (copy != 0) {
            arena_free_list0_clone(copy);
        }
        battle_mld_file_id_release(config->model_08);
        arena_free_list0_clone(state);
        task->flags_18 |= 0x40;
        battle_state.count_1C4--;
        return;
    }
    state->frame_00++;
    battle_command_task_abort_check(config, &task->phase_19);
}
