typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct BattleModelProjectileTaskState BattleModelProjectileTaskState;

typedef struct {
    u32 pad_00;
    u32 count_04;
} BattleModelProjectileTaskAuxiliary;

typedef struct {
    void *object_00;
    void *context_04;
    void *value_08;
    BattleModelProjectileTaskAuxiliary *auxiliary_0C;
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
    BattleModelProjectileTaskState *state_4C;
    void *resource_50;
    int marker_54;
} BattleModelProjectileTaskPayload;

typedef struct {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleModelProjectileTaskPayload *payload_24;
} BattleModelProjectileTaskTask;

struct BattleModelProjectileTaskState {
    s16 frame_00;
    s16 count_02;
    void *context_04;
    void *value_08;
    void *allocated_0C;
    float progress_10;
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
    Vec3 velocity_54;
    Vec3 word_delta_60;
    Vec3 vector_delta_6C;
    s16 vector_start_78;
    s16 vector_count_7A;
    u8 callback_7C[0x18];
    s16 second_start_94;
    s16 second_count_96;
    s16 pair_98[2];
    float phase_step_9C;
    s16 word_start_A0;
    s16 word_end_A2;
    s16 active_end_A4;
    s16 active_reset_A6;
    s16 interval_A8;
    u8 pad_AA[2];
};

typedef struct {
    u8 pad_00[0x1C4];
    int pending_1C4;
} BattleModelProjectileTaskGlobals;

typedef struct {
    u32 words[10];
} RenderContext;

extern BattleModelProjectileTaskGlobals battle_state;
extern float lbl_80348638;
extern float lbl_80348648;
extern double lbl_80348650;
extern float lbl_80348658;
extern float lbl_8034865C;
extern double lbl_80348678;
extern int battle_projectile_saved_mode;

extern void battle_mld_add_reference(void *resource);
extern void battle_mld_file_id_release(void *resource);
extern void battle_effect_attachment_matrix_create(u32 flags, void *context, s16 parameter, void *destination);
extern void *arena_allocate_tracked(u32 size);
extern void battle_motion_matrix_push(void *object, void *source, int, int);
extern void battle_vector_copy(void *source, void *destination);
extern void battle_model_record_read_chunk_value(void *object, void *destination, int mode, s16 value);
extern void battle_object_operation_return_one(void *object, void *destination);
extern void chunk_edit_set_texture_flags_file(void *object, int value);
extern void battle_character_aim_at_last_node(void *source, void *destination, void *context);
extern void battle_object_local_to_world(void *source, void *destination, void *context);
extern void chunk_edit_first_drawable_chunk(void *handle, s16 *values, int mode);
extern int battle_render_get_secondary_mode(void);
extern void battle_render_set_secondary_mode(int value);
extern void draw_context_init_default(RenderContext *context);
extern void battle_effect_render_context_init(RenderContext *context, float progress, u32 flags, u8 *output);
extern int draw_context_push(RenderContext *context);
extern void render_texture_select_list(void *value);
extern void battle_model_reference_draw_blended(BattleModelProjectileTaskPayload *, int, void *, void *, void *, float);
extern void battle_model_reference_draw_with_motion(BattleModelProjectileTaskPayload *, int, void *, void *, void *, float);
extern void draw_context_pop(int value);
extern void battle_trail_task_spawn_from_record(BattleModelProjectileTaskTask *task);
extern void battle_motion_matrix_remove_by_node(void *object, void *resource, u16 value);
extern void arena_free_list0_clone(void *value);
extern void battle_command_task_abort_check(void *callback, u8 *state);

void battle_model_projectile_task(BattleModelProjectileTaskTask *task)
{
    BattleModelProjectileTaskPayload *payload = task->payload_24;
    BattleModelProjectileTaskState *state = payload->state_4C;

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
        if ((state->flags_2C & 0x8000) != 0) {
            void *source = payload->object_00;
            state->allocated_0C = arena_allocate_tracked(0x40);
            battle_motion_matrix_push(state->allocated_0C, source, 0, 0);
        }

        {
            float factor = lbl_8034865C;
            payload->words_28[0] = (int)(factor * state->initial_48.x);
            payload->words_28[1] = (int)(factor * state->initial_48.y);
            payload->words_28[2] = (int)(factor * state->initial_48.z);
        }

        if (state->frame_00 >= state->active_34) {
            if (state->fade_in_36 != 0) {
                state->progress_10 = lbl_80348648 +
                                     lbl_80348658 / (float)state->fade_in_36;
            } else {
                state->progress_10 = lbl_80348648;
            }
        } else {
            state->progress_10 = lbl_80348648;
        }

        battle_vector_copy(&state->callback_7C, &payload->vector_34);
        battle_model_record_read_chunk_value(*(void **)((u8 *)payload->nested_10 + 8),
                    &payload->auxiliary_0C, 0, payload->value_16);
        if (state->pair_98[0] != 0 || state->pair_98[1] != 0) {
            battle_object_operation_return_one(payload->object_00, &state->handle_18);
            chunk_edit_set_texture_flags_file(payload->object_00, 0);
        }
        if (state->active_end_A4 < state->active_reset_A6) {
            break;
        }
        state->active_reset_A6 = state->end_32;
        break;

    case 3:
        if (state->frame_00 >= state->active_34 &&
            state->progress_10 < 0.0f &&
            state->frame_00 < state->end_32) {
            state->progress_10 += 1.0f / (float)state->fade_in_36;
            if (state->progress_10 > 0.0f) {
                state->progress_10 = 0.0f;
            }
        }

        if (state->frame_00 >= state->end_32 &&
            state->start_30 < state->end_32) {
            if (state->fade_out_38 != 0) {
                state->progress_10 -= 1.0f / (float)state->fade_out_38;
                if (state->progress_10 <= -1.0f) {
                    state->progress_10 = -1.0f;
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
            state->frame_00 >= state->active_end_A4 &&
            state->frame_00 < state->active_reset_A6) {
            state->vector_3C.x += state->velocity_54.x;
            state->vector_3C.y += state->velocity_54.y;
            state->vector_3C.z += state->velocity_54.z;
        }

        if (state->word_start_A0 == state->word_end_A2 ||
            (state->word_end_A2 > state->frame_00 &&
             state->word_start_A0 <= state->frame_00)) {
            float factor = lbl_8034865C;
            payload->words_28[0] += (int)(factor * state->word_delta_60.x);
            payload->words_28[1] += (int)(factor * state->word_delta_60.y);
            payload->words_28[2] += (int)(factor * state->word_delta_60.z);
        }

        if (state->vector_count_7A > 0 &&
            state->frame_00 >= state->vector_start_78) {
            payload->vector_34.x += state->vector_delta_6C.x;
            payload->vector_34.y += state->vector_delta_6C.y;
            payload->vector_34.z += state->vector_delta_6C.z;
            state->vector_count_7A--;
        }

        if (state->second_count_96 > 0 &&
            state->frame_00 >= state->second_start_94) {
            payload->vector_34.x += *(float *)((u8 *)state + 0x88);
            payload->vector_34.y += *(float *)((u8 *)state + 0x8C);
            payload->vector_34.z += *(float *)((u8 *)state + 0x90);
            state->second_count_96--;
        }

        if (payload->vector_34.x < 0.0f) payload->vector_34.x = 0.0f;
        if (payload->vector_34.y < 0.0f) payload->vector_34.y = 0.0f;
        if (payload->vector_34.z < 0.0f) payload->vector_34.z = 0.0f;

        if (payload->auxiliary_0C != 0) {
            {
                float phase = state->phase_14;
                phase += state->phase_step_9C;
                state->phase_14 = phase;
            }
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

        if (state->pair_98[0] != 0 || state->pair_98[1] != 0) {
            s16 values[2];
            values[0] = state->pair_98[0];
            values[1] = state->pair_98[1];
            chunk_edit_first_drawable_chunk(state->handle_18, values, 0);
        }

        if ((int)payload->resource_50 > 0x195DC &&
            (int)payload->resource_50 < 0x195FA) {
            battle_projectile_saved_mode = battle_render_get_secondary_mode();
            battle_render_set_secondary_mode(0x01000000);
        }
        {
            RenderContext context;
            u8 saved_output;
            void *result;

            draw_context_init_default(&context);
            saved_output = payload->output_44;
            battle_effect_render_context_init(&context, state->progress_10, state->flags_2C,
                        &payload->output_44);
            if (draw_context_push(&context) != 0) {
                render_texture_select_list(payload->value_08);
                result = 0;
                battle_model_record_read_chunk_value(*(void **)((u8 *)payload->nested_10 + 8),
                            &result, 1, payload->value_16);
                if (result != 0) {
                    battle_model_reference_draw_blended(payload, -1, state->value_08,
                                payload->auxiliary_0C, result, state->phase_14);
                } else {
                    battle_model_reference_draw_with_motion(payload, -1, state->value_08,
                                payload->auxiliary_0C, result, state->phase_14);
                }
                draw_context_pop(0);
            }
            payload->output_44 = saved_output;
        }

        if (state->interval_A8 != 0 &&
            state->count_02 % state->interval_A8 == 0) {
            battle_trail_task_spawn_from_record(task);
        }
        if ((int)payload->resource_50 > 0x195DC &&
            (int)payload->resource_50 < 0x195FA) {
            battle_render_set_secondary_mode(battle_projectile_saved_mode);
        }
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
        if (state->allocated_0C != 0) {
            battle_motion_matrix_remove_by_node(state->allocated_0C, payload->object_00, 0);
            arena_free_list0_clone(state->allocated_0C);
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
