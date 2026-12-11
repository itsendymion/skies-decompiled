typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleTrailCopyTaskState {
    s16 count_00;
    s16 limit_02;
    s16 duration_04;
    u8 pad_06[2];
    f32 rate_08;
    void *resource_0C;
    void *resource_10;
    void *handle_14;
    u8 pad_18[0x10];
    u32 flags_28;
    Vec3f position_2C;
    f32 value_38;
    s16 index_3C;
    u8 pad_3E[2];
    f32 value_40;
    s16 index_44;
    u8 pad_46[2];
} BattleTrailCopyTaskState;

typedef struct BattleTrailCopyTaskPayload {
    void *resource_00;
    u8 pad_04[4];
    void *resource_08;
    void *resource_0C;
    void *resource_10;
    u8 pad_14[2];
    s16 index_16;
    u8 pad_18[4];
    Vec3f position_1C;
    u8 pad_28[0x1C];
    u8 active_44;
    u8 pad_45[7];
    BattleTrailCopyTaskState *state_4C;
    u32 resource_50;
    u32 resource_54;
} BattleTrailCopyTaskPayload;

typedef struct BattleTrailCopyTaskNode {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0xA];
    BattleTrailCopyTaskPayload *payload_24;
} BattleTrailCopyTaskNode;

typedef struct BattleTrailCopyTaskContext {
    u32 words[10];
} BattleTrailCopyTaskContext;

extern f32 lbl_80348698;
extern f32 lbl_8034869C;
extern f32 lbl_803486A0;

extern void battle_mld_add_reference(void *resource);
extern void battle_mld_file_id_release(void *resource);
extern void arena_free_list0_clone(void *resource);
extern void battle_character_aim_at_last_node(Vec3f *out, Vec3f *in, void *flags);
extern void battle_object_local_to_world(Vec3f *out, Vec3f *in, void *flags);
extern int battle_effect_flags_to_render_mode(u32 flags);
extern void battle_effect_draw_quad(int enabled, BattleTrailCopyTaskPayload *payload, s16 index, f32 amount,
                        void *resource, s16 value, int mode);
extern void battle_model_reference_draw_blended(BattleTrailCopyTaskPayload *payload, s16 index, void *resource, void *object,
                        void *handle, f32 amount);
extern void battle_model_reference_draw_with_motion(BattleTrailCopyTaskPayload *payload, s16 index, void *resource, void *object,
                        f32 amount);
extern void draw_context_init_default(void *matrix);
extern int draw_context_push(void *matrix);
extern void draw_context_pop(int value);
extern void render_texture_select_list(void *resource);
extern void battle_model_record_read_chunk_value(void *resource, void **out, int count, s16 index);
extern void battle_vector_copy(Vec3f *source, Vec3f *destination);
extern void battle_effect_render_context_init(void *state, f32 value, u32 flags, u8 *out);
extern int battle_command_task_abort_check(void *object, u8 *state);

typedef struct BattleTrailCopyTaskGlobals {
    u8 pad_00[0x1C4];
    u32 active_count_1C4;
} BattleTrailCopyTaskGlobals;

extern BattleTrailCopyTaskGlobals battle_state;

void battle_trail_copy_task(BattleTrailCopyTaskNode *node) {
    BattleTrailCopyTaskPayload *payload = node->payload_24;
    BattleTrailCopyTaskState *state = payload->state_4C;

    switch (node->state_19) {
    case 0:
        battle_mld_add_reference(state->handle_14);
        node->state_19 = 1;
        node->payload_24->resource_50 = (u32)state->handle_14;
        node->payload_24->resource_54 = (u32)-1;
        /* fall through */
    case 1:
        if (state->duration_04 != 0) {
            state->rate_08 = (lbl_8034869C + state->value_38) / (f32)state->duration_04;
        }
        node->state_19 = 2;
        /* fall through */
    case 2:
        if (state->count_00 >= state->limit_02) {
            if (state->rate_08 != lbl_803486A0) {
                state->value_38 -= state->rate_08;
                if (state->count_00 > state->limit_02 + state->duration_04 ||
                    state->value_38 <= lbl_80348698) {
                    state->value_38 = lbl_80348698;
                    node->state_19 = 250;
                }
            } else {
                node->state_19 = 250;
            }
        }

        if (state->resource_10 == 0) {
            switch (state->flags_28 & 0xF) {
            case 2:
                break;
            case 3:
                battle_character_aim_at_last_node(&state->position_2C, &payload->position_1C, state->resource_0C);
                break;
            case 0:
                battle_object_local_to_world(&state->position_2C, &payload->position_1C, state->resource_0C);
                break;
            }
        } else {
            battle_vector_copy(&state->position_2C, &payload->position_1C);
        }

        if ((state->flags_28 & 0x04000000) != 0 || payload->resource_00 == 0) {
            int enabled = 0;
            int mode;
            f32 amount;
            if ((state->flags_28 & 0x20000000) != 0) {
                enabled = 1;
            }
            if (state->index_3C < 0) {
                state->index_3C = 0;
            }
            mode = battle_effect_flags_to_render_mode(state->flags_28);
            amount = state->value_38;
            battle_effect_draw_quad(enabled, payload, state->index_3C, amount, state->resource_10,
                        state->index_44, mode);
        } else {
            BattleTrailCopyTaskContext context;
            u8 old_active;
            f32 amount;
            draw_context_init_default(&context);
            old_active = payload->active_44;
            amount = state->value_38;
            battle_effect_render_context_init(&context, amount, state->flags_28, &payload->active_44);
            if (draw_context_push(&context) != 0) {
                render_texture_select_list(payload->resource_08);
                {
                    void *handle = 0;
                    battle_model_record_read_chunk_value(*(void **)((u8 *)payload->resource_10 + 8), &handle, 1,
                                payload->index_16);
                    if (handle != 0) {
                        battle_model_reference_draw_blended(payload, state->index_3C, state->resource_10,
                                    payload->resource_0C, handle, state->value_40);
                    } else if ((state->flags_28 & 0x8000) != 0 && state->resource_10 != 0 &&
                               payload->resource_0C != 0) {
                        battle_model_reference_draw_with_motion(payload, state->index_3C, state->resource_10, 0,
                                    state->value_40);
                    } else {
                        battle_model_reference_draw_with_motion(payload, state->index_3C, state->resource_10,
                                    payload->resource_0C, state->value_40);
                    }
                }
                draw_context_pop(0);
            }
            payload->active_44 = old_active;
        }
        break;
    case 249:
    case 250:
        battle_mld_file_id_release(state->handle_14);
        if (state->resource_10 != 0) {
            arena_free_list0_clone(state->resource_10);
        }
        arena_free_list0_clone(state);
        node->flags_18 |= 0x40;
        battle_state.active_count_1C4--;
        return;
    default:
        break;
    }

    state->count_00++;
    battle_command_task_abort_check(&state->pad_18[0], &node->state_19);
}
