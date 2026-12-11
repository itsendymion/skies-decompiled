typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct BattleAttachedEffectModelTaskState BattleAttachedEffectModelTaskState;

typedef struct {
    u32 pad_00;
    u32 count_04;
} BattleAttachedEffectModelTaskAuxiliary;

typedef struct {
    void *object_00;
    void *context_04;
    void *value_08;
    BattleAttachedEffectModelTaskAuxiliary *auxiliary_0C;
    void *nested_10;
    u8 pad_14[2];
    s16 value_16;
    u8 pad_18[4];
    Vec3 vector_1C;
    u32 words_28[3];
    Vec3 vector_34;
    u8 pad_40[4];
    u8 output_44;
    u8 pad_45[7];
    BattleAttachedEffectModelTaskState *state_4C;
    void *resource_50;
    int marker_54;
} BattleAttachedEffectModelTaskPayload;

typedef struct {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleAttachedEffectModelTaskPayload *payload_24;
} BattleAttachedEffectModelTaskTask;

struct BattleAttachedEffectModelTaskState {
    s16 frame_00;
    s16 count_02;
    void *context_04;
    void *value_08;
    float progress_0C;
    s16 computed_10;
    u8 pad_12[2];
    float phase_14;
    void *handle_18;
    u8 callback_1C[8];
    void *resource_24;
    u8 pad_28[4];
    u32 flags_2C;
    u16 control_flags_30;
    s16 start_32;
    s16 end_34;
    s16 active_36;
    s16 fade_in_38;
    s16 fade_out_3A;
    s16 parameter_3C;
    u8 pad_3E[2];
    Vec3 vector_40;
    Vec3 initial_4C;
    u8 transform_58[0x100];
    s16 transform_start_158;
    s16 transform_end_15A;
    Vec3 velocity_15C;
    Vec3 word_delta_168;
    Vec3 vector_delta_174;
    s16 vector_start_180;
    s16 vector_count_182;
    u8 callback_184[0x0C];
    s16 pair_190[2];
    float phase_step_194;
    s16 word_start_198;
    s16 word_end_19A;
    s16 render_value_19C;
    u8 pad_19E[2];
    u8 special_parameters_1A0[0x0C];
    float special_amount_1AC;
    s16 special_value_1B0;
    s16 special_value_1B2;
    s16 active_end_1B4;
    s16 active_reset_1B6;
    s16 periodic_1B8;
    u8 pad_1BA[2];
    int lazy_handle_1BC;
};

typedef struct {
    u8 pad_00[0x1C4];
    int pending_1C4;
} BattleAttachedEffectModelTaskGlobals;

typedef struct {
    u32 words[10];
} RenderContext;

extern BattleAttachedEffectModelTaskGlobals battle_state;
extern float lbl_80348638;
extern float lbl_80348648;
extern double lbl_80348650;
extern float lbl_80348658;
extern const float lbl_8034865C;
extern double lbl_80348678;

extern void battle_mld_add_reference(void *resource);
extern void battle_mld_file_id_release(void *resource);
extern int battle_character_partner_property(void *context, int mode);
extern void battle_effect_attachment_matrix_create(u32 flags, void *context, s16 parameter, void *destination);
extern void battle_vector_copy(void *source, void *destination);
extern int battle_point_xz_within_67_5(void *vector);
extern void battle_point_transform_optional(void *source, void *destination, void *transform);
extern void battle_model_record_read_chunk_value(void *object, void *destination, int mode, s16 value);
extern void battle_object_operation_return_one(void *object, void *destination);
extern void chunk_edit_set_texture_flags_file(void *object, int value);
extern void battle_character_aim_at_last_node(void *source, void *destination, void *context);
extern void battle_object_local_to_world(void *source, void *destination, void *context);
extern void chunk_edit_first_drawable_chunk(void *handle, s16 *values, int mode);
extern s16 battle_effect_keyframe_value(s16 count, void *transform, s16 start, s16 end);
extern void battle_effect_set_draw_mask(int enabled, BattleAttachedEffectModelTaskTask *task);
extern void battle_effect_draw_quad(int special, BattleAttachedEffectModelTaskPayload *payload, s16 computed,
                        float progress, void *value, s16 render_value, int mode);
extern void draw_context_init_default(RenderContext *context);
extern void battle_effect_render_context_init(RenderContext *context, float progress, u32 flags,
                        u8 *output);
extern int draw_context_push(RenderContext *context);
extern void render_texture_select_list(void *value);
extern void battle_shatter_spawn_task(BattleAttachedEffectModelTaskPayload *payload, void *value, float amount,
                        s16 frame, void *parameters, s16 value_a, s16 value_b,
                        int special, void *callback, float progress);
extern void battle_model_reference_draw_blended(BattleAttachedEffectModelTaskPayload *, int, void *, void *, void *, float);
extern void battle_model_reference_draw_with_motion(BattleAttachedEffectModelTaskPayload *, int, void *, void *, void *, float);
extern void draw_context_pop(int value);
extern void battle_trail_task_spawn_from_record_fields(BattleAttachedEffectModelTaskTask *task);
extern void battle_motion_matrix_remove_by_node(void *object, void *resource, u16 value);
extern void arena_free_list0_clone(void *value);
extern void battle_command_task_abort_check(void *callback, u8 *state);

void battle_attached_effect_model_task(BattleAttachedEffectModelTaskTask *task)
{
    BattleAttachedEffectModelTaskPayload *payload;
    BattleAttachedEffectModelTaskState *state;
    int event;
    int special;

    event = 0;
    special = 0;
    payload = task->payload_24;
    state = payload->state_4C;
    if ((state->flags_2C & 0x200) != 0) {
        special = 1;
    }

    if (state->lazy_handle_1BC == 0) {
        if ((state->control_flags_30 & 0x1000) != 0) {
            state->lazy_handle_1BC = battle_character_partner_property(state->context_04, 1);
        } else {
            state->lazy_handle_1BC = battle_character_partner_property(state->context_04, 0);
        }
    }

    switch (task->state_19) {
    case 0:
        battle_mld_add_reference(state->resource_24);
        task->state_19 = 1;
        task->payload_24->resource_50 = state->resource_24;
        task->payload_24->marker_54 = -1;
        /* fall through */
    case 1:
        if ((state->control_flags_30 & 0x8000) != 0) {
            if (state->lazy_handle_1BC == 0) {
                break;
            }
            task->state_19 = 2;
        } else {
            task->state_19 = 2;
        }
        /* fall through */

    case 2:
        if (state->frame_00 == 0) {
            battle_effect_attachment_matrix_create(state->flags_2C, state->context_04,
                        state->parameter_3C, &state->value_08);
        }
        if (state->frame_00 < state->start_32) {
            break;
        }

        {
            task->state_19 = 3;
            payload->words_28[0] =
                (int)(lbl_8034865C * state->initial_4C.x);
            payload->words_28[1] =
                (int)(lbl_8034865C * state->initial_4C.y);
            payload->words_28[2] =
                (int)(lbl_8034865C * state->initial_4C.z);
        }

        if (state->frame_00 >= state->active_36) {
            if (state->fade_in_38 != 0) {
                state->progress_0C = lbl_80348648 +
                                     lbl_80348658 / (float)state->fade_in_38;
            } else {
                state->progress_0C = lbl_80348648;
            }
        } else {
            state->progress_0C = lbl_80348648;
        }

        battle_vector_copy(&state->callback_184, &payload->vector_34);
        battle_model_record_read_chunk_value(*(void **)((u8 *)payload->nested_10 + 8),
                    &payload->auxiliary_0C, 0, payload->value_16);
        if (state->pair_190[0] != 0 || state->pair_190[1] != 0) {
            battle_object_operation_return_one(payload->object_00, &state->handle_18);
            chunk_edit_set_texture_flags_file(payload->object_00, 0);
        }
        if (state->active_end_1B4 < state->active_reset_1B6) {
            break;
        }
        state->active_reset_1B6 = state->end_34;
        if (state->active_reset_1B6 == 0) {
            state->active_reset_1B6 = 999;
        }
        break;

    case 3:
        if (state->frame_00 >= state->active_36 &&
            state->progress_0C < 0.0f &&
            ((state->frame_00 < state->end_34 &&
              (state->control_flags_30 & 0x8000) != 0) ||
             (state->lazy_handle_1BC == 0 &&
              (state->control_flags_30 & 0x8000) == 0))) {
            state->progress_0C += 1.0f / (float)state->fade_in_38;
            if (state->progress_0C > 0.0f) {
                state->progress_0C = 0.0f;
            }
        }

        if (state->frame_00 >= state->end_34 ||
            (state->lazy_handle_1BC != 0 &&
             (state->control_flags_30 & 0x8000) == 0)) {
            if (state->fade_out_3A != 0) {
                state->progress_0C -= 1.0f / (float)state->fade_out_3A;
                if (state->progress_0C <= -1.0f) {
                    state->progress_0C = -1.0f;
                    task->state_19 = 0xFA;
                }
            } else {
                task->state_19 = 0xFA;
            }
        }

        if (state->value_08 == 0) {
            switch (state->flags_2C & 0xF) {
            case 3:
                battle_character_aim_at_last_node(&state->vector_40, &payload->vector_1C,
                            state->context_04);
                break;
            case 0:
                battle_object_local_to_world(&state->vector_40, &payload->vector_1C,
                            state->context_04);
                break;
            case 1:
                battle_vector_copy(&state->vector_40, &payload->vector_1C);
                break;
            }
            if (battle_point_xz_within_67_5(&payload->vector_1C) == 0) {
                task->state_19 = 0xFA;
            }
        } else {
            Vec3 transformed;

            battle_vector_copy(&state->vector_40, &payload->vector_1C);
            battle_point_transform_optional(&payload->vector_1C, &transformed, state->value_08);
            if (battle_point_xz_within_67_5(&transformed) == 0) {
                task->state_19 = 0xFA;
            }
        }

        if ((state->flags_2C & 0x8000) != 0 &&
            state->lazy_handle_1BC != 0) {
            event = 1;
        }
        if ((state->flags_2C & 0x8000) == 0 &&
            state->lazy_handle_1BC == 0) {
            event = 1;
        }

        if (event != 0 &&
            state->frame_00 >= state->active_end_1B4 &&
            state->frame_00 < state->active_reset_1B6) {
            state->vector_40.x += state->velocity_15C.x;
            state->vector_40.y += state->velocity_15C.y;
            state->vector_40.z += state->velocity_15C.z;
        }

        if (state->word_start_198 == state->word_end_19A ||
            (state->word_end_19A > state->frame_00 &&
             state->word_start_198 <= state->frame_00 && event != 0)) {
            float factor = lbl_8034865C;
            payload->words_28[0] += (int)(factor * state->word_delta_168.x);
            payload->words_28[1] += (int)(factor * state->word_delta_168.y);
            payload->words_28[2] += (int)(factor * state->word_delta_168.z);
        }

        if (state->vector_count_182 > 0 &&
            state->frame_00 >= state->vector_start_180 && event != 0) {
            payload->vector_34.x += state->vector_delta_174.x;
            payload->vector_34.y += state->vector_delta_174.y;
            payload->vector_34.z += state->vector_delta_174.z;
            state->vector_count_182--;
        }

        if (payload->vector_34.x < 0.0f) payload->vector_34.x = 0.0f;
        if (payload->vector_34.y < 0.0f) payload->vector_34.y = 0.0f;
        if (payload->vector_34.z < 0.0f) payload->vector_34.z = 0.0f;

        if (event != 0) {
            state->computed_10 =
                battle_effect_keyframe_value(state->count_02, state->transform_58,
                            state->transform_start_158,
                            state->transform_end_15A);
        }

        if (payload->auxiliary_0C != 0 && event != 0) {
            float phase = state->phase_14 + state->phase_step_194;
            state->phase_14 = phase;
            if (state->phase_14 >=
                (float)payload->auxiliary_0C->count_04 - 1.0f) {
                if ((state->flags_2C & 0x08000000) != 0) {
                    state->phase_14 =
                        (float)payload->auxiliary_0C->count_04 - 1.0f;
                } else {
                    state->phase_14 = 0.0f;
                }
            }
        }

        if (state->pair_190[0] != 0 || state->pair_190[1] != 0) {
            s16 values[2];
            values[0] = state->pair_190[0];
            values[1] = state->pair_190[1];
            if (event != 0) {
                chunk_edit_first_drawable_chunk(state->handle_18, values, 0);
            }
        }

        if ((state->flags_2C & 0x04000000) != 0 || payload->object_00 == 0) {
            int direct = 0;
            int mode;
            if ((state->flags_2C & 0x20000000) != 0) {
                direct = 1;
            }
            if (state->computed_10 < 0) {
                state->computed_10 = 0;
            }
            if ((state->flags_2C & 0x80) != 0) {
                mode = 1;
            } else if ((state->flags_2C & 0x40) != 0) {
                mode = 2;
            } else if ((state->flags_2C & 0x10) != 0) {
                mode = 3;
            } else {
                mode = 0;
            }
            battle_effect_draw_quad(direct, payload, state->computed_10, state->progress_0C,
                        state->value_08, state->render_value_19C, mode);
        } else {
            RenderContext context;
            u8 saved_output;
            void *result;

            draw_context_init_default(&context);
            saved_output = payload->output_44;
            battle_effect_render_context_init(&context, state->progress_0C, state->flags_2C,
                        &payload->output_44);
            if (draw_context_push(&context) != 0) {
                render_texture_select_list(payload->value_08);
                result = 0;
                if ((state->control_flags_30 & 0x2000) != 0 &&
                    state->lazy_handle_1BC != 0) {
                    battle_shatter_spawn_task(payload, state->value_08,
                                state->special_amount_1AC, 0,
                                state->special_parameters_1A0,
                                state->special_value_1B0,
                                state->special_value_1B2, special,
                                state->callback_1C,
                                state->progress_0C);
                    task->state_19 = 0xFA;
                } else {
                    battle_model_record_read_chunk_value(*(void **)((u8 *)payload->nested_10 + 8),
                                &result, 1, payload->value_16);
                    if (result != 0) {
                        battle_model_reference_draw_blended(payload, state->computed_10,
                                    state->value_08, payload->auxiliary_0C,
                                    result, state->phase_14);
                    } else {
                        battle_model_reference_draw_with_motion(payload, state->computed_10,
                                    state->value_08, payload->auxiliary_0C,
                                    result, state->phase_14);
                    }
                }
                draw_context_pop(0);
            }
            payload->output_44 = saved_output;
        }
        if (state->periodic_1B8 != 0 &&
            state->frame_00 >= state->active_end_1B4 &&
            state->frame_00 < state->active_reset_1B6 &&
            state->count_02 % state->periodic_1B8 == 0 && event != 0) {
            battle_trail_task_spawn_from_record_fields(task);
        }
        state->count_02++;
        break;

    case 0xF9:
    case 0xFA:
        battle_mld_file_id_release(state->resource_24);
        {
            s16 index = state->parameter_3C;
            void *handle = state->context_04;
            u32 flags = state->flags_2C;

            if (state->value_08 != 0) {
                switch (flags & 0xF) {
                case 0:
                case 4:
                case 5:
                    break;
                default:
                    battle_motion_matrix_remove_by_node(state->value_08,
                        *(void **)((u8 *)*(void **)((u8 *)*(void **)((u8 *)handle + 0x24) + 0x4C) + 0x154),
                        (u16)index);
                    break;
                }
                arena_free_list0_clone(state->value_08);
            }
        }
        arena_free_list0_clone(state);
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

    if (task->state_19 > 1) {
        state->frame_00++;
    }
    battle_command_task_abort_check(&state->callback_1C, &task->state_19);
}
