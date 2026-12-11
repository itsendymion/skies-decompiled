typedef float f32;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleScrollingOverlayTaskConfig {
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
    s16 scroll_x_122;
    s16 scroll_y_124;
    u8 blue_126;
    u8 green_127;
    u8 red_128;
} BattleScrollingOverlayTaskConfig;

typedef struct BattleScrollingOverlayTaskState {
    s16 frame_00;
    s16 counter_02;
    u8 pad_04[4];
    f32 opacity_08;
    s16 transform_0C;
    s16 offset_x_0E;
    s16 offset_y_10;
    u8 pad_12[2];
    BattleScrollingOverlayTaskConfig *config_14;
} BattleScrollingOverlayTaskState;

typedef struct BattleScrollingOverlayTaskPayload {
    u8 pad_00[8];
    void *resource_08;
    u8 pad_0C[0x40];
    BattleScrollingOverlayTaskState *state_4C;
    s32 model_50;
    s32 marker_54;
} BattleScrollingOverlayTaskPayload;

typedef struct BattleScrollingOverlayTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 phase_19;
    u8 pad_1A[0xA];
    BattleScrollingOverlayTaskPayload *payload_24;
} BattleScrollingOverlayTaskTask;

typedef struct BattleScrollingOverlayTaskGlobals {
    u8 pad_00[0x1C4];
    s32 count_1C4;
} BattleScrollingOverlayTaskGlobals;

typedef struct BattleScrollingOverlayTaskQuad {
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
} BattleScrollingOverlayTaskQuad;

typedef struct BattleScrollingOverlayTaskRenderState {
    u32 values[10];
} BattleScrollingOverlayTaskRenderState;

extern BattleScrollingOverlayTaskGlobals battle_state;
extern const f32 lbl_80348698;
extern const f32 lbl_8034869C;
extern const f32 lbl_803486A4;

extern void battle_mld_add_reference(u32 model);
extern void battle_mld_file_id_release(u32 model);
extern s16 battle_effect_keyframe_value(s16 counter, void *table, s16 start, s16 end);
extern void draw_context_init_default(BattleScrollingOverlayTaskRenderState *render);
extern s32 draw_context_push(BattleScrollingOverlayTaskRenderState *render);
extern void draw_context_pop(void *arg);
extern void battle_render_set_blend_from_flags(s32 arg);
extern s32 battle_render_get_submit_flags(void);
extern void battle_render_set_submit_flags(s32 mode);
extern void battle_draw_quad(BattleScrollingOverlayTaskQuad *quad);
extern void arena_free_list0_clone(BattleScrollingOverlayTaskState *state);
extern void battle_command_task_abort_check(BattleScrollingOverlayTaskConfig *config, u8 *phase);

void battle_scrolling_overlay_task(BattleScrollingOverlayTaskTask *task)
{
    BattleScrollingOverlayTaskPayload *payload = task->payload_24;
    BattleScrollingOverlayTaskState *state = payload->state_4C;
    BattleScrollingOverlayTaskRenderState render;
    BattleScrollingOverlayTaskQuad quad;
    s32 saved;

    switch (task->phase_19) {
    case 0:
        battle_mld_add_reference(state->config_14->model_08);
        task->phase_19 = 1;
        task->payload_24->model_50 = state->config_14->model_08;
        task->payload_24->marker_54 = -1;
    case 1:
        if (state->frame_00 < state->config_14->start_14) {
            break;
        }
        if (state->frame_00 >= state->config_14->fade_in_start_18) {
            if (state->config_14->fade_in_1A != 0) {
                state->opacity_08 = lbl_80348698 + lbl_8034869C / (f32)state->config_14->fade_in_1A;
            } else {
                state->opacity_08 = lbl_80348698;
            }
        } else {
            state->opacity_08 = lbl_80348698;
        }
        task->phase_19 = 2;
    case 2:
        if (state->frame_00 >= state->config_14->fade_in_start_18 &&
            state->opacity_08 < 0.0f &&
            state->frame_00 < state->config_14->end_16) {
            state->opacity_08 += 1.0f / (f32)state->config_14->fade_in_1A;
            if (state->opacity_08 > 0.0f) {
                state->opacity_08 = 0.0f;
            }
        }
        if (state->frame_00 >= state->config_14->end_16 &&
            state->config_14->start_14 < state->config_14->end_16) {
            if (state->config_14->fade_out_1C != 0) {
                state->opacity_08 -= 1.0f / (f32)state->config_14->fade_out_1C;
                if (state->opacity_08 <= -1.0f) {
                    state->opacity_08 = -1.0f;
                    task->phase_19 = 0xFA;
                }
            } else {
                task->phase_19 = 0xFA;
            }
        }
        state->transform_0C = battle_effect_keyframe_value(state->counter_02, (u8 *)state->config_14 + 0x1E,
                                          state->config_14->transform_start_11E,
                                          state->config_14->transform_end_120);
        draw_context_init_default(&render);
        if (state->config_14->flags_10 & 0x20000000) {
            render.values[7] = 8;
            render.values[8] = 10;
        }
        if (draw_context_push(&render) != 0) {
            quad.x0 = 0;
            quad.y0 = 0;
            quad.x1 = 0x280;
            quad.y1 = 0x1E0;
            if (state->config_14->flags_10 & 0x200000) {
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
            quad.color0[1] = state->config_14->red_128;
            quad.color0[2] = state->config_14->green_127;
            quad.color0[3] = state->config_14->blue_126;
            quad.color1[0] = (s32)(lbl_803486A4 * state->opacity_08) + 0xFF;
            quad.color1[1] = state->config_14->red_128;
            quad.color1[2] = state->config_14->green_127;
            quad.color1[3] = state->config_14->blue_126;
            quad.color2[0] = (s32)(lbl_803486A4 * state->opacity_08) + 0xFF;
            quad.color2[1] = state->config_14->red_128;
            quad.color2[2] = state->config_14->green_127;
            quad.color2[3] = state->config_14->blue_126;
            quad.color3[0] = (s32)(lbl_803486A4 * state->opacity_08) + 0xFF;
            quad.color3[1] = state->config_14->red_128;
            quad.color3[2] = state->config_14->green_127;
            quad.color3[3] = state->config_14->blue_126;
            state->offset_x_0E += state->config_14->scroll_x_122;
            state->offset_y_10 += state->config_14->scroll_y_124;
            if (state->offset_x_0E < -0xFF) {
                state->offset_x_0E = 0xFF;
            }
            if (state->offset_x_0E > 0xFF) {
                state->offset_x_0E = -0xFF;
            }
            if (state->offset_y_10 < -0xFF) {
                state->offset_y_10 = 0xFF;
            }
            if (state->offset_y_10 > 0xFF) {
                state->offset_y_10 = -0xFF;
            }
            quad.u0 = state->offset_x_0E;
            quad.v0 = state->offset_y_10;
            quad.u1 = quad.u0 + 0xFF;
            quad.v1 = quad.v0;
            quad.u2 = quad.u1;
            quad.v2 = quad.v0 + 0xFF;
            quad.u3 = quad.u0;
            quad.v3 = quad.v2;
            battle_render_set_blend_from_flags(0);
            saved = battle_render_get_submit_flags();
            switch (payload->model_50) {
            case 0x19E15:
                battle_render_set_submit_flags(0x1000);
                break;
            default:
                battle_render_set_submit_flags(0x5000);
                break;
            }
            battle_draw_quad(&quad);
            battle_render_set_submit_flags(saved);
            draw_context_pop(0);
        }
        state->counter_02++;
        break;
    case 0xF9:
    case 0xFA:
        battle_mld_file_id_release(state->config_14->model_08);
        arena_free_list0_clone(state);
        task->flags_18 |= 0x40;
        battle_state.count_1C4--;
        return;
    }
    state->frame_00++;
    battle_command_task_abort_check(state->config_14, &task->phase_19);
}
