typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct BattleCommandEffectModelTaskState BattleCommandEffectModelTaskState;

typedef struct {
    u32 pad_00;
    u32 count_04;
} BattleCommandEffectModelTaskAuxiliary;

typedef struct {
    void *object_00;
    void *context_04;
    void *value_08;
    BattleCommandEffectModelTaskAuxiliary *auxiliary_0C;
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
    BattleCommandEffectModelTaskState *state_4C;
    void *resource_50;
    int marker_54;
} BattleCommandEffectModelTaskPayload;

typedef struct {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandEffectModelTaskPayload *payload_24;
} BattleCommandEffectModelTaskTask;

struct BattleCommandEffectModelTaskState {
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
    s16 start_30;
    s16 end_32;
    s16 active_34;
    s16 fade_in_36;
    s16 fade_out_38;
    s16 parameter_3A;
    Vec3 vector_3C;
    Vec3 initial_48;
    u8 transform_54[0x100];
    s16 transform_start_154;
    s16 transform_end_156;
    Vec3 velocity_158;
    Vec3 word_delta_164;
    Vec3 vector_delta_170;
    s16 vector_start_17C;
    s16 vector_count_17E;
    u8 callback_180[0x0C];
    Vec3 second_delta_18C;
    s16 second_start_198;
    s16 second_count_19A;
    s16 pair_19C[2];
    float phase_step_1A0;
    s16 word_start_1A4;
    s16 word_end_1A6;
    s16 render_value_1A8;
    s16 special_frame_1AA;
    u8 special_parameters_1AC[0x0C];
    float special_amount_1B8;
    s16 special_value_1BC;
    s16 special_value_1BE;
    s16 active_end_1C0;
    s16 active_reset_1C2;
};

typedef struct {
    u8 pad_00[0x1C4];
    int pending_1C4;
} BattleCommandEffectModelTaskGlobals;

typedef struct {
    u32 words[10];
} RenderContext;

extern BattleCommandEffectModelTaskGlobals battle_state;
extern float lbl_80348638;
extern float lbl_80348648;
extern double lbl_80348650;
extern float lbl_80348658;
extern float lbl_8034865C;
extern double lbl_80348678;

extern void battle_mld_add_reference(void *resource);
extern void battle_mld_file_id_release(void *resource);
extern void battle_effect_attachment_matrix_create(u32 flags, void *context, s16 parameter, void *destination);
extern void battle_vector_copy(void *source, void *destination);
extern void battle_model_record_read_chunk_value(void *object, void *destination, int mode, s16 value);
extern void battle_object_operation_return_one(void *object, void *destination);
extern void chunk_edit_set_texture_flags_file(void *object, int value);
extern void battle_character_aim_at_last_node(void *source, void *destination, void *context);
extern void battle_object_local_to_world(void *source, void *destination, void *context);
extern void chunk_edit_first_drawable_chunk(void *handle, s16 *values, int mode);
extern s16 battle_effect_keyframe_value(s16 count, void *transform, s16 start, s16 end);
extern void battle_effect_set_draw_mask(int enabled, BattleCommandEffectModelTaskTask *task);
extern void battle_effect_draw_quad(int special, BattleCommandEffectModelTaskPayload *payload, s16 computed,
                        float progress, void *value, s16 render_value, int mode);
extern void draw_context_init_default(RenderContext *context);
extern void battle_effect_render_context_init(RenderContext *context, float progress, u32 flags,
                        u8 *output);
extern int draw_context_push(RenderContext *context);
extern void render_texture_select_list(void *value);
extern void battle_shatter_spawn_task(BattleCommandEffectModelTaskPayload *payload, void *value, float amount,
                        s16 frame, void *parameters, s16 value_a, s16 value_b,
                        int special, void *callback, float progress);
extern void battle_model_reference_draw_blended(BattleCommandEffectModelTaskPayload *, int, void *, void *, void *, float);
extern void battle_model_reference_draw_with_motion(BattleCommandEffectModelTaskPayload *, int, void *, void *, void *, float);
extern void draw_context_pop(int value);
extern void battle_motion_matrix_remove_by_node(void *object, void *resource, u16 value);
extern void arena_free_list0_clone(void *value);
extern void battle_command_task_abort_check(void *callback, u8 *state);

void battle_command_effect_model_task(BattleCommandEffectModelTaskTask *task)
{
    BattleCommandEffectModelTaskPayload *payload;
    BattleCommandEffectModelTaskState *state;
    int special;

    special = 0;
    payload = task->payload_24;
    state = payload->state_4C;
    if ((state->flags_2C & 0x200) != 0) {
        special = 1;
    }

    switch (task->state_19) {
    case 0:
        battle_mld_add_reference(state->resource_24);
        task->state_19 = 1;
        task->payload_24->resource_50 = state->resource_24;
        task->payload_24->marker_54 = -1;
        /* fall through */
    case 1:
        if (state->frame_00 < state->start_30) {
            break;
        }

        task->state_19 = 3;
        battle_effect_attachment_matrix_create(state->flags_2C, state->context_04,
                    state->parameter_3A, &state->value_08);
        {
            float factor = lbl_8034865C;
            payload->words_28[0] = (int)(factor * state->initial_48.x);
            payload->words_28[1] = (int)(factor * state->initial_48.y);
            payload->words_28[2] = (int)(factor * state->initial_48.z);
        }

        if (state->frame_00 >= state->active_34) {
            if (state->fade_in_36 != 0) {
                state->progress_0C = lbl_80348648 +
                                     lbl_80348658 / (float)state->fade_in_36;
            } else {
                state->progress_0C = lbl_80348648;
            }
        } else {
            state->progress_0C = lbl_80348648;
        }

        battle_vector_copy(&state->callback_180, &payload->vector_34);
        battle_model_record_read_chunk_value(*(void **)((u8 *)payload->nested_10 + 8),
                    &payload->auxiliary_0C, 0, payload->value_16);
        if (state->pair_19C[0] != 0 || state->pair_19C[1] != 0) {
            battle_object_operation_return_one(payload->object_00, &state->handle_18);
            chunk_edit_set_texture_flags_file(payload->object_00, 0);
        }
        if (state->active_end_1C0 < state->active_reset_1C2) {
            break;
        }
        state->active_reset_1C2 = state->end_32;
        break;

    case 3:
        if (state->frame_00 >= state->active_34 &&
            state->progress_0C < 0.0f &&
            state->frame_00 < state->end_32) {
            state->progress_0C += 1.0f / (float)state->fade_in_36;
            if (state->progress_0C > 0.0f) {
                state->progress_0C = 0.0f;
            }
        }

        if (state->frame_00 >= state->end_32 &&
            state->start_30 < state->end_32) {
            if (state->fade_out_38 != 0) {
                state->progress_0C -= 1.0f / (float)state->fade_out_38;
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
                battle_character_aim_at_last_node(&state->vector_3C, &payload->vector_1C,
                            state->context_04);
                break;
            case 0:
                battle_object_local_to_world(&state->vector_3C, &payload->vector_1C,
                            state->context_04);
                break;
            case 1:
                battle_vector_copy(&state->vector_3C, &payload->vector_1C);
                break;
            }
        } else {
            battle_vector_copy(&state->vector_3C, &payload->vector_1C);
        }

        if ((state->flags_2C & 0xF) != 3 &&
            state->frame_00 >= state->active_end_1C0 &&
            state->frame_00 < state->active_reset_1C2) {
            state->vector_3C.x += state->velocity_158.x;
            state->vector_3C.y += state->velocity_158.y;
            state->vector_3C.z += state->velocity_158.z;
        }

        if (state->word_start_1A4 == state->word_end_1A6 ||
            (state->word_end_1A6 > state->frame_00 &&
             state->word_start_1A4 <= state->frame_00)) {
            float factor = lbl_8034865C;
            payload->words_28[0] += (int)(factor * state->word_delta_164.x);
            payload->words_28[1] += (int)(factor * state->word_delta_164.y);
            payload->words_28[2] += (int)(factor * state->word_delta_164.z);
        }

        if (state->vector_count_17E > 0 &&
            state->frame_00 >= state->vector_start_17C) {
            payload->vector_34.x += state->vector_delta_170.x;
            payload->vector_34.y += state->vector_delta_170.y;
            payload->vector_34.z += state->vector_delta_170.z;
            state->vector_count_17E--;
        }

        if (state->second_count_19A > 0 &&
            state->frame_00 >= state->second_start_198) {
            payload->vector_34.x += state->second_delta_18C.x;
            payload->vector_34.y += state->second_delta_18C.y;
            payload->vector_34.z += state->second_delta_18C.z;
            state->second_count_19A--;
        }

        if (payload->vector_34.x < 0.0f) payload->vector_34.x = 0.0f;
        if (payload->vector_34.y < 0.0f) payload->vector_34.y = 0.0f;
        if (payload->vector_34.z < 0.0f) payload->vector_34.z = 0.0f;

        state->computed_10 = battle_effect_keyframe_value(state->count_02, state->transform_54,
                                         state->transform_start_154,
                                         state->transform_end_156);

        if (payload->auxiliary_0C != 0) {
            float phase = state->phase_14 + state->phase_step_1A0;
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

        if (state->pair_19C[0] != 0 || state->pair_19C[1] != 0) {
            s16 values[2];
            values[0] = state->pair_19C[0];
            values[1] = state->pair_19C[1];
            chunk_edit_first_drawable_chunk(state->handle_18, values, 0);
        }

        battle_effect_set_draw_mask(1, task);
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
                        state->value_08, state->render_value_1A8, mode);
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
                if (state->special_frame_1AA != 0 &&
                    state->frame_00 >= state->special_frame_1AA) {
                    battle_shatter_spawn_task(payload, state->value_08,
                                state->special_amount_1B8,
                                state->special_frame_1AA,
                                state->special_parameters_1AC,
                                state->special_value_1BC,
                                state->special_value_1BE, special,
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
        battle_effect_set_draw_mask(0, task);
        state->count_02++;
        break;

    case 0xF9:
    case 0xFA:
        battle_mld_file_id_release(state->resource_24);
        {
            s16 index = state->parameter_3A;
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

    state->frame_00++;
    battle_command_task_abort_check(&state->callback_1C, &task->state_19);
}
