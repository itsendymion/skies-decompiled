typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

typedef struct { float x, y, z; } Vec3;
typedef struct BattleAttachedEffectTaskState BattleAttachedEffectTaskState;
typedef struct BattleAttachedEffectTaskConfig BattleAttachedEffectTaskConfig;
typedef struct { u32 pad_00; u32 count_04; } Auxiliary;
typedef struct {
    u8 pad_000[0x154];
    void *resource_154;
} OwnerState;
typedef struct {
    u8 pad_00[0x4C];
    OwnerState *state_4C;
} OwnerPayload;
typedef struct {
    u8 pad_00[0x10];
    void *nested_10;
    u8 pad_14[0x10];
    OwnerPayload *payload_24;
} Owner;

typedef struct {
    void *object_00;
    void *context_04;
    void *value_08;
    Auxiliary *auxiliary_0C;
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
    BattleAttachedEffectTaskState *state_4C;
    void *resource_50;
    int marker_54;
} Payload;

typedef struct {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    Payload *payload_24;
} Task;

struct BattleAttachedEffectTaskState {
    s16 frame_00;
    s16 gate_count_02;
    Owner *owner_04;
    void *value_08;
    float progress_0C;
    s16 computed_10;
    u8 pad_12[2];
    float phase_14;
    s16 vector_count_18;
    s16 second_count_1A;
    Vec3 current_1C;
    void *handle_28;
    u8 auxiliary_snapshot_2C[0x0C];
    u32 reset_38;
    u8 pad_3C[4];
    float phase_step_40;
    float reset_value_44;
    Vec3 previous_48;
    Vec3 working_54;
    u8 pad_60[4];
    int latch_64;
    BattleAttachedEffectTaskConfig *config_68;
};

struct BattleAttachedEffectTaskConfig {
    u8 pad_000[0x10];
    u32 flags_010;
    s16 start_014;
    s16 end_016;
    s16 active_018;
    s16 fade_in_01A;
    s16 fade_out_01C;
    s16 parameter_01E;
    Vec3 base_020;
    Vec3 initial_02C;
    u8 transform_038[0x100];
    s16 transform_start_138;
    s16 transform_end_13A;
    Vec3 velocity_13C;
    Vec3 word_delta_148;
    Vec3 vector_delta_154;
    s16 vector_start_160;
    s16 vector_count_162;
    Vec3 initial_vector_164;
    Vec3 second_delta_170;
    s16 second_start_17C;
    s16 second_count_17E;
    s16 pair_180[2];
    float phase_step_184;
    s16 word_start_188;
    s16 word_end_18A;
    s16 render_value_18C;
    s16 active_end_18E;
    s16 active_reset_190;
};

typedef struct { u8 pad_00[0x1C4]; int pending_1C4; } Globals;
typedef struct { u32 words[10]; } RenderContext;

extern Globals battle_state;
extern void battle_effect_attachment_matrix_create(u32, void *, s16, void *);
extern void battle_vector_copy(void *, void *);
extern void battle_vector_add(void *, void *);
extern void battle_model_record_read_chunk_value(void *, void *, int, s16);
extern void battle_object_operation_return_one(void *, void *);
extern void chunk_edit_set_texture_flags_file(void *, int);
extern u8 battle_key_animation_step_one_stream(void *);
extern void battle_character_aim_at_last_node(void *, void *, void *);
extern void battle_object_local_to_world(void *, void *, void *);
extern s16 battle_effect_keyframe_value(s16, void *, s16, s16);
extern void chunk_edit_first_drawable_chunk(void *, s16 *, int);
extern void battle_effect_draw_quad(int, Payload *, s16, float, void *, s16, int);
extern void draw_context_init_default(RenderContext *);
extern void battle_effect_render_context_init(RenderContext *, float, u32, u8 *);
extern int draw_context_push(RenderContext *);
extern void battle_object_bind_texture_list(void *);
extern void battle_model_reference_draw_attached(Payload *, int, void *, void *, void *, int, float);
extern void draw_context_pop(int);
extern void arena_free_list0_clone(void *);

extern float lbl_80348638;
extern float lbl_80348648;
extern double lbl_80348650;
extern float lbl_80348658;
extern float lbl_8034865C;
extern void battle_mld_add_reference(void *);
extern void battle_mld_file_id_release(void *);
extern void battle_effect_set_draw_mask(int, Task *);
extern void battle_motion_matrix_remove_by_node(void *, void *, u16);
extern void battle_command_task_abort_check(void *, u8 *);

#define config (state->config_68)

void battle_configured_effect_model_task(Task *task)
{
    Payload *payload = task->payload_24;
    BattleAttachedEffectTaskState *state = payload->state_4C;

    switch (task->state_19) {
    case 0:
        battle_mld_add_reference(*(void **)((u8 *)state->config_68 + 8));
        task->state_19 = 1;
        task->payload_24->resource_50 =
            *(void **)((u8 *)state->config_68 + 8);
        task->payload_24->marker_54 = -1;
        /* fall through */
    case 1:
        if (state->frame_00 < config->start_014) {
            break;
        }

        battle_effect_attachment_matrix_create(config->flags_010, state->owner_04,
                    config->parameter_01E, &state->value_08);
        {
            float factor = lbl_8034865C;
            payload->words_28[0] = (int)(factor * config->initial_02C.x);
            payload->words_28[1] = (int)(factor * config->initial_02C.y);
            payload->words_28[2] = (int)(factor * config->initial_02C.z);
        }
        if (state->frame_00 >= config->active_018) {
            if (config->fade_in_01A != 0) {
                state->progress_0C = lbl_80348648 +
                    lbl_80348658 / (float)config->fade_in_01A;
            } else {
                state->progress_0C = lbl_80348648;
            }
        } else {
            state->progress_0C = lbl_80348648;
        }
        battle_vector_copy(&config->initial_vector_164, &payload->vector_34);
        state->vector_count_18 = config->vector_count_162;
        state->second_count_1A = config->second_count_17E;
        battle_model_record_read_chunk_value(*(void **)((u8 *)payload->nested_10 + 8),
                    &payload->auxiliary_0C, 0, payload->value_16);
        *(Auxiliary **)&state->auxiliary_snapshot_2C[0] = payload->auxiliary_0C;
        state->phase_step_40 = config->phase_step_184;
        if (config->pair_180[0] != 0 || config->pair_180[1] != 0) {
            battle_object_operation_return_one(payload->object_00, &state->handle_28);
            chunk_edit_set_texture_flags_file(payload->object_00, 0);
        }
        battle_vector_copy(&config->base_020, &state->current_1C);
        if (config->active_end_18E >= config->active_reset_190) {
            config->active_reset_190 = config->end_016;
        }
        task->state_19 = 3;
        break;

    case 3: {
        battle_vector_copy(&state->current_1C, &state->working_54);
        if ((config->flags_010 & 0x04000000) != 0 || payload->object_00 == 0) {
            if (payload->auxiliary_0C != 0) {
                if (battle_key_animation_step_one_stream(&state->auxiliary_snapshot_2C) == 1 &&
                    (config->flags_010 & 0x08000000) == 0) {
                    state->reset_value_44 = lbl_80348638;
                    state->reset_38 = 0;
                }
                battle_vector_copy(&state->previous_48, &state->current_1C);
                battle_vector_add(&state->working_54, &state->current_1C);
            }
        }

        if (state->frame_00 >= config->active_018 &&
            state->progress_0C < 0.0f &&
            state->frame_00 < config->end_016) {
            state->progress_0C += 1.0f / (float)config->fade_in_01A;
            if (state->progress_0C > 0.0f) {
                state->progress_0C = 0.0f;
            }
        }
        if (state->frame_00 >= config->end_016 &&
            config->start_014 < config->end_016) {
            if (config->fade_out_01C != 0) {
                state->progress_0C -= 1.0f / (float)config->fade_out_01C;
                if (state->progress_0C <= -1.0f) {
                    state->progress_0C = -1.0f;
                    task->state_19 = 0xFA;
                }
            } else {
                task->state_19 = 0xFA;
            }
        }

        if (state->value_08 == 0) {
            switch (config->flags_010 & 0xF) {
            case 3:
                battle_character_aim_at_last_node(&state->current_1C, &payload->vector_1C,
                            state->owner_04);
                break;
            case 0:
                battle_object_local_to_world(&state->current_1C, &payload->vector_1C,
                            state->owner_04);
                break;
            case 1:
                battle_vector_copy(&state->current_1C, &payload->vector_1C);
                break;
            }
        } else {
            battle_vector_copy(&state->current_1C, &payload->vector_1C);
        }
        battle_vector_copy(&state->working_54, &state->current_1C);

        if ((config->flags_010 & 0xF) != 3 &&
            state->frame_00 >= config->active_end_18E &&
            state->frame_00 < config->active_reset_190) {
            state->current_1C.x += config->velocity_13C.x;
            state->current_1C.y += config->velocity_13C.y;
            state->current_1C.z += config->velocity_13C.z;
        }
        if (config->word_start_188 == config->word_end_18A ||
            (config->word_end_18A > state->frame_00 &&
             config->word_start_188 <= state->frame_00)) {
            float factor = lbl_8034865C;
            payload->words_28[0] += (int)(factor * config->word_delta_148.x);
            payload->words_28[1] += (int)(factor * config->word_delta_148.y);
            payload->words_28[2] += (int)(factor * config->word_delta_148.z);
        }
        if (state->vector_count_18 > 0 &&
            state->frame_00 >= config->vector_start_160) {
            payload->vector_34.x += config->vector_delta_154.x;
            payload->vector_34.y += config->vector_delta_154.y;
            payload->vector_34.z += config->vector_delta_154.z;
            state->vector_count_18--;
        }
        if (state->second_count_1A > 0 &&
            state->frame_00 >= config->second_start_17C) {
            payload->vector_34.x += config->second_delta_170.x;
            payload->vector_34.y += config->second_delta_170.y;
            payload->vector_34.z += config->second_delta_170.z;
            state->second_count_1A--;
        }
        if (payload->vector_34.x < 0.0f) payload->vector_34.x = 0.0f;
        if (payload->vector_34.y < 0.0f) payload->vector_34.y = 0.0f;
        if (payload->vector_34.z < 0.0f) payload->vector_34.z = 0.0f;

        state->computed_10 = battle_effect_keyframe_value(state->gate_count_02,
                                         config->transform_038,
                                         config->transform_start_138,
                                         config->transform_end_13A);
        if (payload->auxiliary_0C != 0 &&
            (*(u32 *)((u8 *)payload->nested_10 + 0x3C) & 0x40000000) == 0) {
            float phase = state->phase_14 + config->phase_step_184;
            state->phase_14 = phase;
            if (state->phase_14 >=
                (float)payload->auxiliary_0C->count_04 - 1.0f) {
                if ((config->flags_010 & 0x08000000) != 0) {
                    state->phase_14 =
                        (float)payload->auxiliary_0C->count_04 - 1.0f;
                } else {
                    state->phase_14 = 0.0f;
                }
            }
        }
        if (config->pair_180[0] != 0 || config->pair_180[1] != 0) {
            s16 values[2];
            if (state->latch_64 != 0 ||
                (*(u32 *)((u8 *)payload->nested_10 + 0x3C) & 0x80000000) == 0) {
                if (state->latch_64 == 0 && (config->flags_010 & 0x20) != 0) {
                    state->latch_64 = 1;
                    *(u32 *)((u8 *)payload->nested_10 + 0x3C) |= 0x80000000;
                }
                values[0] = config->pair_180[0];
                values[1] = config->pair_180[1];
                chunk_edit_first_drawable_chunk(state->handle_28, values, 0);
            }
        }

        battle_effect_set_draw_mask(1, task);
        if ((config->flags_010 & 0x04000000) != 0 || payload->object_00 == 0) {
            int special = 0;
            int mode;

            if ((config->flags_010 & 0x20000000) != 0) special = 1;
            if (state->computed_10 < 0) state->computed_10 = 0;
            if ((config->flags_010 & 0x80) != 0) mode = 1;
            else if ((config->flags_010 & 0x40) != 0) mode = 2;
            else if ((config->flags_010 & 0x10) != 0) mode = 3;
            else mode = 0;
            battle_effect_draw_quad(special, payload, state->computed_10,
                        state->progress_0C, state->value_08,
                        config->render_value_18C, mode);
        } else {
            RenderContext context;
            u8 saved_output;
            void *result;
            int render_flag;

            draw_context_init_default(&context);
            saved_output = payload->output_44;
            battle_effect_render_context_init(&context, state->progress_0C, config->flags_010,
                        &payload->output_44);
            switch ((u32)task->payload_24->resource_50) {
            case 0x175130:
            case 0x17520A:
            case 0x1755DE:
            case 0x1D01C9:
            case 0x1D01CA:
            case 0x1D01CB:
            case 0x1D2CC1:
            case 0x1D2CC2:
                payload->output_44 = 0;
                break;
            }
            if (draw_context_push(&context) != 0) {
                battle_object_bind_texture_list(payload->value_08);
                result = 0;
                battle_model_record_read_chunk_value(*(void **)((u8 *)payload->nested_10 + 8),
                            &result, 1, payload->value_16);
                render_flag = 0;
                if ((config->flags_010 & 0x2000) != 0) render_flag = 1;
                battle_model_reference_draw_attached(payload, state->computed_10, state->value_08,
                            payload->auxiliary_0C, result, render_flag,
                            state->phase_14);
                draw_context_pop(0);
            }
            payload->output_44 = saved_output;
        }
        battle_effect_set_draw_mask(0, task);
        state->gate_count_02++;
        break;
    }

    case 0xF9:
    case 0xFA:
        if (state->latch_64 != 0) {
            u32 flags = *(u32 *)((u8 *)payload->nested_10 + 0x3C);
            *(u32 *)((u8 *)payload->nested_10 + 0x3C) =
                (flags << 1) >> 1;
        }
        battle_mld_file_id_release(*(void **)((u8 *)config + 8));
        {
            s16 index;
            Owner *handle;
            u32 flags;
            BattleAttachedEffectTaskConfig *cleanup_config;

            cleanup_config = state->config_68;
            index = cleanup_config->parameter_01E;
            handle = state->owner_04;
            flags = cleanup_config->flags_010;

            if (state->value_08 != 0) {
                switch (flags & 0xF) {
                case 0:
                case 4:
                case 5:
                    break;
                default:
                    battle_motion_matrix_remove_by_node(state->value_08,
                        handle->payload_24->state_4C->resource_154,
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
    battle_command_task_abort_check(config, &task->state_19);
}
