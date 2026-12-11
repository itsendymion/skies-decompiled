typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleBouncingDebrisTaskVec3 {
    f32 x;
    f32 y;
    f32 z;
} BattleBouncingDebrisTaskVec3;

typedef struct BattleBouncingDebrisTaskCallback {
    u8 pad_00[0x06];
    s16 flags_06;
} BattleBouncingDebrisTaskCallback;

typedef struct BattleBouncingDebrisTaskState {
    s16 current_00;
    s16 start_02;
    s16 end_04;
    u8 pad_06[0x02];
    BattleBouncingDebrisTaskVec3 value_08;
    BattleBouncingDebrisTaskVec3 value_14;
    BattleBouncingDebrisTaskVec3 value_20;
    f32 step_2C;
    f32 scale_30;
    f32 initial_34;
    u8 pad_38[0x08];
    u32 flags_40;
    u32 context_flags_44;
    u8 phase_48;
    u8 phase_limit_49;
    s16 bounce_4A;
    s16 bounce_limit_4C;
    f32 value_50;
    u8 pad_54[0x44];
    f32 value_98;
    f32 value_9C;
    f32 value_A0;
    u8 pad_A4[0x138];
    int helper_1DC;
    BattleBouncingDebrisTaskCallback callback_1E0;
} BattleBouncingDebrisTaskState;

typedef struct BattleBouncingDebrisTaskTask BattleBouncingDebrisTaskTask;

typedef struct BattleBouncingDebrisTaskPayload {
    u8 pad_00[0x08];
    void *value_08;
    u8 pad_0C[0x10];
    BattleBouncingDebrisTaskVec3 vector_1C;
    u32 words_28[3];
    f32 values_34[3];
    u8 pad_40[0x04];
    u8 output_44;
    u8 pad_45[0x07];
    BattleBouncingDebrisTaskState *state_4C;
    void *resource_50;
    s32 resource_54;
} BattleBouncingDebrisTaskPayload;

struct BattleBouncingDebrisTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleBouncingDebrisTaskPayload *payload_24;
};

typedef struct BattleBouncingDebrisTaskGlobals {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
} BattleBouncingDebrisTaskGlobals;

typedef struct BattleBouncingDebrisTaskContext {
    u32 words[10];
} BattleBouncingDebrisTaskContext;

extern BattleBouncingDebrisTaskGlobals battle_state;
extern const f32 lbl_80348820;
extern const f32 lbl_8034883C;
extern const f32 lbl_80348844;
extern const f32 lbl_80348860;
extern int battle_debris_saved_mode;
extern int battle_mld_add_reference(int value);
extern int battle_mld_file_id_release(int value);
extern void battle_vector_copy(void *source, void *destination);
extern int float_store_zero_return_one(f32 *value, f32 x, f32 z);
extern int game_rand(void);
extern int battle_render_get_secondary_mode(void);
extern void battle_render_set_secondary_mode(int value);
extern void draw_context_init_default(BattleBouncingDebrisTaskContext *context);
extern int draw_context_push(BattleBouncingDebrisTaskContext *context);
extern void draw_context_pop(int value);
extern void battle_object_bind_texture_list(void *value);
extern void battle_model_reference_draw_attached(void *value, int arg1, int arg2, void *arg3, int arg4, int arg5,
                        f32 amount);
extern void battle_command_task_abort_check(void *value, u8 *state);
extern void battle_effect_render_context_init(BattleBouncingDebrisTaskContext *context, f32 value, u32 flags, u8 *output);
extern void arena_free_list0_clone(void *value);

void battle_bouncing_debris_task(BattleBouncingDebrisTaskTask *task) {
    BattleBouncingDebrisTaskPayload *payload = task->payload_24;
    BattleBouncingDebrisTaskState *state = payload->state_4C;
    f32 saved = lbl_80348820;

    switch (task->state_19) {
    case 0:
        battle_mld_add_reference(state->helper_1DC);
        payload->values_34[0] = state->initial_34;
        payload->values_34[1] = state->initial_34;
        payload->values_34[2] = state->initial_34;
        payload->words_28[0] += (s32)(lbl_80348844 * state->value_98);
        payload->words_28[1] += (s32)(lbl_80348844 * state->value_9C);
        payload->words_28[2] += (s32)(lbl_80348844 * state->value_A0);
        task->state_19 = 1;
        task->payload_24->resource_50 = (void *)state->helper_1DC;
        task->payload_24->resource_54 = -1;
        /* fall through */
    case 1:
        if (state->current_00 < state->start_02) {
            break;
        }
        task->state_19 = 2;
        battle_vector_copy(&state->value_14, &state->value_20);
        /* fall through */
    case 2:
        payload->words_28[0] += (s32)(lbl_80348844 * state->value_98);
        payload->words_28[1] += (s32)(lbl_80348844 * state->value_9C);
        payload->words_28[2] += (s32)(lbl_80348844 * state->value_A0);
        state->value_08.x += state->value_20.x;
        state->value_08.y += state->value_20.y;
        state->value_08.z += state->value_20.z;
        state->value_20.x *= state->scale_30;
        state->value_20.y += state->step_2C;
        state->value_20.z *= state->scale_30;

        if (state->current_00 >= state->end_04) {
            if (state->phase_48 <= state->phase_limit_49) {
                state->phase_48 = 0;
                task->state_19 = 0xFA;
            } else {
                state->phase_48 -= state->phase_limit_49;
            }
        }

        if ((state->flags_40 & 0x80000000) != 0) {
            float_store_zero_return_one(&payload->vector_1C.y, state->value_08.x, state->value_08.z);
            if (payload->vector_1C.y >= state->value_08.y) {
                state->value_08.y = payload->vector_1C.y;
                if (state->value_14.y < lbl_80348820) {
                    if (state->value_50 != lbl_80348820) {
                        state->value_20.y *= state->value_50;
                    } else {
                        state->value_20.y *= state->scale_30;
                    }
                } else if (state->value_50 != lbl_80348820) {
                    state->value_20.y = state->value_14.y * state->value_50;
                } else {
                    state->value_20.y = state->value_14.y * state->scale_30;
                }
                if (state->value_20.y < lbl_80348820) {
                    state->value_20.y *= lbl_8034883C;
                }
                state->value_08.y = lbl_80348820;
                state->bounce_4A++;
            }
            if ((state->flags_40 & 0x00400000) != 0) {
                f32 candidate;

                candidate = state->value_98;
                if (candidate == lbl_80348820)
                    goto select_second;
                saved = candidate;
                state->value_98 = lbl_80348820;
                goto select_done;

            select_second:
                candidate = state->value_9C;
                if (candidate == lbl_80348820)
                    goto select_third;
                saved = candidate;
                state->value_9C = lbl_80348820;
                goto select_done;

            select_third:
                candidate = state->value_A0;
                if (candidate == lbl_80348820)
                    goto select_done;
                saved = candidate;
                state->value_A0 = lbl_80348820;

            select_done:

                switch (game_rand() % 3) {
                case 0:
                    state->value_98 = saved;
                    break;
                case 1:
                    state->value_9C = saved;
                    break;
                case 2:
                    state->value_A0 = saved;
                    break;
                }
            }
        }

        battle_vector_copy(&state->value_08, &payload->vector_1C);
        if ((u32)task->payload_24->resource_50 - 0x001D0000u == 0x3C61u) {
            battle_debris_saved_mode = battle_render_get_secondary_mode();
            battle_render_set_secondary_mode(0x01004000);
        }
        {
            BattleBouncingDebrisTaskContext context;
            u8 saved_output;

            draw_context_init_default(&context);
            saved_output = payload->output_44;
            battle_effect_render_context_init(&context,
                        ((f32)state->phase_48 / lbl_80348860) + lbl_8034883C,
                        state->context_flags_44, &payload->output_44);
            if (draw_context_push(&context) != 0) {
                battle_object_bind_texture_list(payload->value_08);
                battle_model_reference_draw_attached(payload, -1, 0, 0, 0, 0, lbl_80348820);
                draw_context_pop(0);
            }
            payload->output_44 = saved_output;
        }
        if ((u32)task->payload_24->resource_50 - 0x001D0000u == 0x3C61u) {
            battle_render_set_secondary_mode(battle_debris_saved_mode);
        }
        break;
    case 0xF9:
    case 0xFA:
        battle_mld_file_id_release(state->helper_1DC);
        arena_free_list0_clone(state);
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

    state->current_00++;
    if ((state->flags_40 & 0x20000000) != 0) {
        if (state->bounce_4A >= state->bounce_limit_4C) {
            state->current_00 = state->end_04;
        }
    }
    battle_command_task_abort_check(&state->callback_1E0, &task->state_19);
}
