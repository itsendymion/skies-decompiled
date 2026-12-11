typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleEffectHoldMemberTaskVec3 {
    f32 x;
    f32 y;
    f32 z;
} BattleEffectHoldMemberTaskVec3;

typedef struct BattleEffectHoldMemberTaskCopy {
    void *value_00;
    u8 pad_04[0x04];
    void *value_08;
    void *value_0C;
    struct BattleEffectHoldMemberTaskRoot *root_10;
    u8 pad_14[0x02];
    s16 index_16;
    u8 pad_18[0x04];
    BattleEffectHoldMemberTaskVec3 vector_1C;
    u32 words_28[3];
    u8 pad_34[0x18];
} BattleEffectHoldMemberTaskCopy;

typedef struct BattleEffectHoldMemberTaskRoot {
    u8 pad_00[0x08];
    void *values_08;
} BattleEffectHoldMemberTaskRoot;

typedef struct BattleEffectHoldMemberTaskResolvedInner {
    u8 pad_00[0x1C];
    BattleEffectHoldMemberTaskVec3 vector_1C;
    u32 words_28[3];
    u8 pad_34[0x18];
    void *state_4C;
} BattleEffectHoldMemberTaskResolvedInner;

typedef struct BattleEffectHoldMemberTaskResolved {
    u8 pad_00[0x24];
    BattleEffectHoldMemberTaskResolvedInner *inner_24;
} BattleEffectHoldMemberTaskResolved;

typedef struct BattleEffectHoldMemberTaskOwner {
    u8 pad_00[0x08];
    int helper_08;
    u32 flags_0C;
    u32 flags_10;
    u8 pad_14[0x04];
    s16 id_18;
    u8 pad_1A[0x02];
    BattleEffectHoldMemberTaskVec3 vector_1C;
    f32 values_28[3];
    f32 step_34;
    s16 threshold_38;
    s16 threshold_3A;
} BattleEffectHoldMemberTaskOwner;

typedef struct BattleEffectHoldMemberTaskInner {
    s16 count_00;
    u8 pad_02[0x06];
    void *handle_08;
    f32 value_0C;
    u8 pad_10[0x0C];
    BattleEffectHoldMemberTaskVec3 vector_1C;
    u32 words_28[3];
    BattleEffectHoldMemberTaskOwner *owner_34;
    s32 ready_38;
} BattleEffectHoldMemberTaskInner;

typedef struct BattleEffectHoldMemberTaskPayload {
    BattleEffectHoldMemberTaskCopy copy_00;
    BattleEffectHoldMemberTaskInner *inner_4C;
    int helper_50;
    int value_54;
} BattleEffectHoldMemberTaskPayload;

typedef struct BattleEffectHoldMemberTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleEffectHoldMemberTaskPayload *payload_24;
} BattleEffectHoldMemberTaskTask;

typedef struct BattleEffectHoldMemberTaskGlobals {
    u8 pad_00[0xF0];
    u32 flags_F0;
    u8 pad_F4[0xD0];
    s32 pending_1C4;
} BattleEffectHoldMemberTaskGlobals;

typedef struct BattleEffectHoldMemberTaskContext {
    u32 words[10];
} BattleEffectHoldMemberTaskContext;

extern BattleEffectHoldMemberTaskGlobals battle_state;
extern const f32 lbl_80348820;
extern const f32 lbl_80348838;
extern const f32 lbl_80348844;
extern BattleEffectHoldMemberTaskResolved *battle_character_find_by_id(s8 index);
extern void battle_mld_add_reference(int value);
extern void battle_mld_file_id_release(int value);
extern void battle_effect_joint_matrix_create(void *source, u32 value, void **handle);
extern void battle_effect_joint_matrix_free(void *source, u32 value, void **handle);
extern void battle_model_record_read_chunk_value(void *root, s32 *out, u32 value_index, s32 record_index);
extern void battle_vector_copy(void *source, void *destination);
extern void battle_vector_copy_words(void *source, void *destination);
extern void arena_free_list0_clone(void *value);
extern void draw_context_init_default(BattleEffectHoldMemberTaskContext *context);
extern int draw_context_push(BattleEffectHoldMemberTaskContext *context);
extern void draw_context_pop(int mode);
extern void battle_object_bind_texture_list(void *value);
extern void battle_model_reference_draw_attached(void *value, int arg1, int arg2, void *arg3, int arg4, int arg5,
                        f32 amount);
extern void battle_command_task_abort_check(void *value, u8 *state);

void battle_effect_hold_member_task(BattleEffectHoldMemberTaskTask *task) {
    BattleEffectHoldMemberTaskPayload *payload = task->payload_24;
    BattleEffectHoldMemberTaskInner *inner = payload->inner_4C;
    void *resolved_state = 0;
    BattleEffectHoldMemberTaskResolved *resolved =
        battle_character_find_by_id((s8)inner->owner_34->id_18);

    if (resolved != 0) {
        resolved_state = resolved->inner_24->state_4C;
    }

    switch (task->state_19) {
    case 0:
        if (resolved == 0) {
            task->state_19 = 3;
            return;
        }
        battle_mld_add_reference(inner->owner_34->helper_08);
        battle_effect_joint_matrix_create(payload->copy_00.value_00, 0, &inner->handle_08);
        battle_model_record_read_chunk_value(payload->copy_00.root_10->values_08,
                    (s32 *)&payload->copy_00.value_0C, 0,
                    payload->copy_00.index_16);
        battle_vector_copy(&inner->owner_34->vector_1C, &payload->copy_00.vector_1C);
        payload->copy_00.words_28[0] =
            (s32)(lbl_80348844 * inner->owner_34->values_28[0]);
        payload->copy_00.words_28[1] =
            (s32)(lbl_80348844 * inner->owner_34->values_28[1]);
        payload->copy_00.words_28[2] =
            (s32)(lbl_80348844 * inner->owner_34->values_28[2]);
        task->state_19 = 1;
        task->payload_24->helper_50 = inner->owner_34->helper_08;
        task->payload_24->value_54 = -1;
        break;
    case 1:
        if (resolved == 0) {
            task->state_19 = 0xFA;
            return;
        }
        if (inner->count_00 < inner->owner_34->threshold_38) {
            break;
        }
        if ((*(u32 *)((u8 *)resolved_state + 0xF0) & 0x40000000) == 0) {
            battle_vector_copy(&resolved->inner_24->vector_1C, &inner->vector_1C);
            battle_vector_copy_words(resolved->inner_24->words_28, inner->words_28);
            *(u32 *)((u8 *)resolved_state + 0xF0) |= 0x40000000;
            inner->ready_38 = 1;
        } else {
            inner->ready_38 = 0;
        }
        *(void **)((u8 *)resolved_state + 0x1FC) = inner->handle_08;
        task->state_19 = 2;
    case 2:
        if (resolved == 0) {
            task->state_19 = 0xFA;
            return;
        }
        if (payload->copy_00.value_0C != 0) {
            inner->value_0C += inner->owner_34->step_34;
            if (inner->value_0C >=
                (f32)*(u32 *)((u8 *)payload->copy_00.value_0C + 4) -
                lbl_80348838) {
                if ((inner->owner_34->flags_10 & 0x08000000) != 0) {
                    inner->value_0C =
                        (f32)*(u32 *)((u8 *)payload->copy_00.value_0C + 4) -
                        lbl_80348838;
                } else {
                    inner->value_0C = lbl_80348820;
                }
            }
        }
        if (inner->count_00 < inner->owner_34->threshold_3A) {
            break;
        }
        *(u32 *)((u8 *)resolved_state + 0x1FC) = 0;
        if (inner->ready_38 != 0) {
            battle_vector_copy(&inner->vector_1C, &resolved->inner_24->vector_1C);
            battle_vector_copy_words(inner->words_28, resolved->inner_24->words_28);
            *(u32 *)((u8 *)resolved_state + 0xF0) &= ~0x40000000;
        }
        task->state_19 = 0xFA;
        break;
    case 0xF9:
        if (resolved_state != 0) {
            *(u32 *)((u8 *)resolved_state + 0x1FC) = 0;
        }
    case 0xFA:
        battle_mld_file_id_release(inner->owner_34->helper_08);
        battle_effect_joint_matrix_free(payload->copy_00.value_00, 0, &inner->handle_08);
        arena_free_list0_clone(inner);
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    case 3:
        arena_free_list0_clone(inner);
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

    {
        BattleEffectHoldMemberTaskContext context;

        draw_context_init_default(&context);
        if (draw_context_push(&context) != 0) {
            battle_object_bind_texture_list(payload->copy_00.value_08);
            battle_model_reference_draw_attached(payload, -1, 0,
                         payload->copy_00.value_0C, 0, 0, inner->value_0C);
            draw_context_pop(0);
        }
    }
    inner->count_00++;
    battle_command_task_abort_check(inner->owner_34, &task->state_19);
}
