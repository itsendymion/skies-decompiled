typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct { float x, y, z; } Vec3;
typedef struct BattleAttachedEffectTaskState BattleAttachedEffectTaskState;
typedef struct BattleAttachedEffectTaskConfig BattleAttachedEffectTaskConfig;

typedef struct { u32 pad_00; u32 count_04; } Auxiliary;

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

typedef struct {
    u8 pad_00[0x3C];
    u32 flags_3C;
} NestedFlags;

typedef struct OuterState {
    u8 pad_000[6];
    s16 code_06;
    s16 code_08;
    u8 pad_00A[0x10 - 0x0A];
    NestedFlags *nested_10;
    u8 pad_014[0xEC - 0x14];
    u32 flags_EC;
    u32 flags_F0;
    u8 pad_0F4[0x164 - 0xF4];
    float terminal_164;
} OuterState;

typedef struct {
    u8 pad_00[0x10];
    void *condition_10;
    u8 pad_14[0x4C - 0x14];
    OuterState *state_4C;
} OuterPayload;
typedef struct { u8 pad_00[0x10]; NestedFlags *nested_10; u8 pad_14[0x10]; OuterPayload *payload_24; } Owner;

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
extern float lbl_80348820;
extern double lbl_80348828;
extern float lbl_80348838;
extern float lbl_8034883C;
extern float lbl_80348844;
extern float lbl_80348854;
extern double lbl_80348858;

extern s8 battle_name_classify_six_pairs(void *value);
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
extern int battle_effect_flags_to_render_mode(u32);
extern void battle_effect_draw_quad(int, Payload *, s16, float, void *, s16, int);
extern void draw_context_init_default(RenderContext *);
extern void battle_effect_render_context_init(RenderContext *, float, u32, u8 *);
extern int draw_context_push(RenderContext *);
extern void battle_object_bind_texture_list(void *);
extern void battle_model_reference_draw_attached(Payload *, int, void *, void *, void *, int, float);
extern void draw_context_pop(int);
extern void battle_effect_attachment_matrix_free(u32, void *, s16, void *);
extern void arena_free_list0_clone(void *);

void battle_attached_effect_task(Task *task) {
    Payload *payload = task->payload_24;
    BattleAttachedEffectTaskState *state;
    OuterState *outer;
    int gate = 1;
    float render_progress;

    state = payload->state_4C;
    outer = state->owner_04->payload_24->state_4C;

    if ((outer->flags_EC & 0x100) != 0 &&
        battle_name_classify_six_pairs((u8 *)state->owner_04->payload_24->condition_10 + 0x0C) < 0 &&
        task->state_19 != 5) {
        task->state_19 = 4;
    }

    switch (task->state_19) {
    case 0:
        task->state_19 = 1;
        /* fall through */
    case 1: {
        if (state->frame_00 < state->config_68->start_014) {
            break;
        }

        battle_effect_attachment_matrix_create(state->config_68->flags_010, state->owner_04,
                    state->config_68->parameter_01E, &state->value_08);
        {
            float factor = lbl_80348844;
            payload->words_28[0] = (int)(factor * state->config_68->initial_02C.x);
            payload->words_28[1] = (int)(factor * state->config_68->initial_02C.y);
            payload->words_28[2] = (int)(factor * state->config_68->initial_02C.z);
        }
        if (state->frame_00 >= state->config_68->active_018) {
            if (state->config_68->fade_in_01A != 0) {
                state->progress_0C = lbl_8034883C +
                    lbl_80348838 / (float)state->config_68->fade_in_01A;
            } else {
                state->progress_0C = lbl_8034883C;
            }
        } else {
            state->progress_0C = lbl_8034883C;
        }
        battle_vector_copy(&state->config_68->initial_vector_164, &payload->vector_34);
        state->vector_count_18 = state->config_68->vector_count_162;
        state->second_count_1A = state->config_68->second_count_17E;
        battle_model_record_read_chunk_value(*(void **)((u8 *)payload->nested_10 + 8),
                    &payload->auxiliary_0C, 0, payload->value_16);
        *(Auxiliary **)&state->auxiliary_snapshot_2C[0] = payload->auxiliary_0C;
        state->phase_step_40 = state->config_68->phase_step_184;
        if (state->config_68->pair_180[0] != 0 || state->config_68->pair_180[1] != 0) {
            battle_object_operation_return_one(payload->object_00, &state->handle_28);
            chunk_edit_set_texture_flags_file(payload->object_00, 0);
        }
        battle_vector_copy(&state->config_68->base_020, &state->current_1C);
        if (state->config_68->active_end_18E >= state->config_68->active_reset_190) {
            state->config_68->active_reset_190 = state->config_68->end_016;
        }
        task->state_19 = 3;
        break;
    }

    case 3:
    case 4: {
        if (state->progress_0C > outer->terminal_164) {
            render_progress = outer->terminal_164;
        } else {
            render_progress = state->progress_0C;
        }
        if (task->state_19 == 4 && render_progress <= lbl_80348854) {
            task->state_19 = 5;
            return;
        }

        switch (outer->code_06) {
        case 0x1E:
            switch (outer->code_08) {
            case 2:
                if ((outer->flags_F0 & 0x10000000) != 0) {
                    if (state->gate_count_02 > 0) {
                        gate = 0;
                    } else {
                        state->gate_count_02++;
                    }
                }
                break;
            case 3:
            case 4:
                state->gate_count_02 = 0;
                gate = 0;
                break;
            default:
                break;
            }
            break;
        default:
            break;
        }

        battle_vector_copy(&state->current_1C, &state->working_54);
        if ((state->config_68->flags_010 & 0x04000000) != 0 || payload->object_00 == 0) {
            if (payload->auxiliary_0C != 0) {
                if (battle_key_animation_step_one_stream(&state->auxiliary_snapshot_2C) == 1 &&
                    (state->config_68->flags_010 & 0x08000000) == 0) {
                    state->reset_value_44 = lbl_80348820;
                    state->reset_38 = 0;
                }
                battle_vector_copy(&state->previous_48, &state->current_1C);
                battle_vector_add(&state->working_54, &state->current_1C);
            }
        }

        if (state->frame_00 >= state->config_68->active_018 &&
            state->progress_0C < 0.0f && state->frame_00 < state->config_68->end_016) {
            state->progress_0C += 1.0f / (float)state->config_68->fade_in_01A;
            if (state->progress_0C > 0.0f) state->progress_0C = 0.0f;
        }

        switch (state->config_68->flags_010 & 0xF) {
            case 3:
                battle_character_aim_at_last_node(&state->config_68->base_020,
                            &payload->vector_1C, state->owner_04);
                break;
            case 0:
                battle_object_local_to_world(&state->config_68->base_020,
                            &payload->vector_1C, state->owner_04);
                state->value_08 = 0;
                break;
            case 1:
            default:
                battle_vector_copy(&state->current_1C, &payload->vector_1C);
                break;
        }
        battle_vector_copy(&state->working_54, &state->current_1C);

        if ((state->config_68->flags_010 & 0xF) != 3 &&
            state->frame_00 >= state->config_68->active_end_18E &&
            state->frame_00 < state->config_68->active_reset_190) {
            state->current_1C.x += state->config_68->velocity_13C.x;
            state->current_1C.y += state->config_68->velocity_13C.y;
            state->current_1C.z += state->config_68->velocity_13C.z;
        }
        if (state->config_68->word_start_188 == state->config_68->word_end_18A ||
            (state->config_68->word_end_18A > state->frame_00 &&
             state->config_68->word_start_188 <= state->frame_00)) {
            float factor = lbl_80348844;
            payload->words_28[0] += (int)(factor * state->config_68->word_delta_148.x);
            payload->words_28[1] += (int)(factor * state->config_68->word_delta_148.y);
            payload->words_28[2] += (int)(factor * state->config_68->word_delta_148.z);
        }
        if (state->vector_count_18 > 0 &&
            state->frame_00 >= state->config_68->vector_start_160) {
            payload->vector_34.x += state->config_68->vector_delta_154.x;
            payload->vector_34.y += state->config_68->vector_delta_154.y;
            payload->vector_34.z += state->config_68->vector_delta_154.z;
            state->vector_count_18--;
        }
        if (state->second_count_1A > 0 &&
            state->frame_00 >= state->config_68->second_start_17C) {
            payload->vector_34.x += state->config_68->second_delta_170.x;
            payload->vector_34.y += state->config_68->second_delta_170.y;
            payload->vector_34.z += state->config_68->second_delta_170.z;
            state->second_count_1A--;
        }
        if (payload->vector_34.x < 0.0f) payload->vector_34.x = 0.0f;
        if (payload->vector_34.y < 0.0f) payload->vector_34.y = 0.0f;
        if (payload->vector_34.z < 0.0f) payload->vector_34.z = 0.0f;

        state->computed_10 = battle_effect_keyframe_value(state->frame_00, state->config_68->transform_038,
                                         state->config_68->transform_start_138,
                                         state->config_68->transform_end_13A);
        if (payload->auxiliary_0C != 0 &&
            (*(u32 *)((u8 *)payload->nested_10 + 0x3C) & 0x40000000) == 0) {
            state->phase_14 += state->config_68->phase_step_184;
            if (state->phase_14 >=
                (float)payload->auxiliary_0C->count_04 - 1.0f) {
                if ((state->config_68->flags_010 & 0x08000000) != 0) {
                    state->phase_14 =
                        (float)payload->auxiliary_0C->count_04 - 1.0f;
                } else {
                    state->phase_14 = 0.0f;
                }
            }
        }

        if (state->config_68->pair_180[0] != 0 || state->config_68->pair_180[1] != 0) {
            s16 values[2];
            if (state->latch_64 != 0 ||
                (*(u32 *)((u8 *)payload->nested_10 + 0x3C) & 0x80000000) == 0) {
                if (state->latch_64 == 0 &&
                    (state->config_68->flags_010 & 0x20) != 0) {
                    state->latch_64 = 1;
                    *(u32 *)((u8 *)payload->nested_10 + 0x3C) |= 0x80000000;
                }
                values[0] = state->config_68->pair_180[0];
                values[1] = state->config_68->pair_180[1];
                chunk_edit_first_drawable_chunk(state->handle_28, values, 0);
            }
        }

        if ((state->config_68->flags_010 & 0x04000000) != 0 || payload->object_00 == 0) {
            int variant = 0;
            int mode;
            if ((state->config_68->flags_010 & 0x20000000) != 0) {
                variant = 1;
            }
            if (state->computed_10 < 0) state->computed_10 = 0;
            if (gate != 0) {
                mode = battle_effect_flags_to_render_mode(state->config_68->flags_010);
                battle_effect_draw_quad(variant, payload, state->computed_10,
                            render_progress, state->value_08,
                            state->config_68->render_value_18C,
                            mode);
            }
        } else {
            RenderContext context;
            u8 saved_output;
            void *result;

            draw_context_init_default(&context);
            saved_output = payload->output_44;
            battle_effect_render_context_init(&context, render_progress, state->config_68->flags_010,
                        &payload->output_44);
            if (draw_context_push(&context) != 0) {
                int render_flag;
                battle_object_bind_texture_list(payload->value_08);
                result = 0;
                battle_model_record_read_chunk_value(*(void **)((u8 *)payload->nested_10 + 8),
                            &result, 1, payload->value_16);
                render_flag = 0;
                if ((state->config_68->flags_010 & 0x2000) != 0) {
                    render_flag = 1;
                }
                if (gate != 0) {
                    battle_model_reference_draw_attached(payload, state->computed_10, state->value_08,
                                payload->auxiliary_0C, result, render_flag,
                                state->phase_14);
                }
                draw_context_pop(0);
            }
            payload->output_44 = saved_output;
        }
        break;
    }

    case 5: {
        if (state->latch_64 != 0) {
            u32 flags = *(u32 *)((u8 *)payload->nested_10 + 0x3C);
            *(u32 *)((u8 *)payload->nested_10 + 0x3C) = (flags << 1) >> 1;
        }
        battle_effect_attachment_matrix_free(state->config_68->flags_010, state->owner_04,
                    state->config_68->parameter_01E, &state->value_08);
        arena_free_list0_clone(state);
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    }
    default:
        break;
    }

    state->frame_00++;
}
