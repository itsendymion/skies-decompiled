typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleBeamEffectTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    struct BattleBeamEffectTaskPayload *payload_24;
} BattleBeamEffectTaskTask;

typedef struct BattleBeamEffectTaskPayload {
    u8 snapshot_00[0x4C];
    struct BattleBeamEffectTaskChild *child_4C;
    int helper_50;
    int helper_status_54;
} BattleBeamEffectTaskPayload;

typedef struct BattleBeamEffectTaskChild {
    s16 current_00;
    s16 index_02;
    void *object_04;
    void *handle_08;
    f32 progress_0C;
    Vec3f vector_10;
    Vec3f vector_1C;
    Vec3f vector_28;
    s16 result_34;
    u8 pad_36[2];
    void *matrix_38;
    struct BattleBeamEffectTaskResource *resource_3C;
} BattleBeamEffectTaskChild;

typedef struct BattleBeamEffectTaskResource {
    s16 pad_00;
    u8 pad_02[6];
    int helper_08;
    u8 pad_0C[4];
    u32 flags_10;
    s16 start_14;
    s16 threshold_16;
    s16 end_18;
    s16 duration_1A;
    s16 duration_1C;
    u8 pad_1C[0x104];
    s16 index_122;
    u8 pad_124[4];
    Vec3f vector_128;
    u8 pad_134[0x0C];
    f32 value_140;
    u8 pad_144[2];
    s16 count_146;
    u16 count_148;
    f32 value_14C;
    u32 value_150;
    u32 value_154;
    f32 value_158;
    f32 value_15C;
    f32 offset_160;
    f32 offset_164;
    f32 offset_168;
    s16 start_16C;
    s16 end_16E;
    s16 multiplier_170;
} BattleBeamEffectTaskResource;

typedef struct BattleBeamEffectTaskContext {
    Vec3f first;
    Vec3f second;
    s16 result;
    u8 pad_16[2];
    void *snapshot_value;
    u32 flags;
    f32 value_2C;
    s16 count_30;
    u16 count_32;
    f32 value_34;
    u32 value_38;
    u32 value_3C;
    f32 value_40;
    f32 value_44;
    u8 alpha_48;
    u8 pad_49[1];
    s16 multiplier_4A;
    void *matrix_4C;
} BattleBeamEffectTaskContext;

typedef struct BattleBeamEffectTaskGlobals {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
} BattleBeamEffectTaskGlobals;

extern BattleBeamEffectTaskGlobals battle_state;
extern const f32 lbl_80348698;
extern const f32 lbl_8034869C;
extern const f32 lbl_803486A0;
extern const f32 lbl_803486A4;
extern void battle_object_local_to_world(Vec3f *input, Vec3f *output, void *object);
extern s32 battle_effect_keyframe_value(s16 value, void *source, s16 first, s16 second);
extern void battle_effect_attachment_matrix_free(u32 flags, void *object, u32 index, void **handle);
extern void battle_effect_attachment_matrix_create(u32 flags, void *object, u32 index, void **handle);
extern void battle_draw_wavy_line(void *context);
extern void battle_mld_add_reference(s32 value);
extern void battle_mld_file_id_release(s32 value);
extern void battle_command_task_abort_check(void *config, u8 *state);
extern void battle_vector_copy(void *source, void *destination);
extern void battle_point_transform_optional(void *source, void *destination, void *handle);
extern void *arena_allocate_tracked(s32 size);
extern void arena_free_list0_clone(void *value);

void battle_beam_effect_task(BattleBeamEffectTaskTask *task)
{
    BattleBeamEffectTaskPayload *payload = task->payload_24;
    BattleBeamEffectTaskChild *child = payload->child_4C;
    switch (task->state_19) {
    case 0:
        battle_mld_add_reference(child->resource_3C->helper_08);
        task->state_19 = 1;
        task->payload_24->helper_50 = child->resource_3C->helper_08;
        task->payload_24->helper_status_54 = -1;
        /* fall through */
    case 1:
        if (child->current_00 < child->resource_3C->start_14) {
            break;
        }
        battle_effect_attachment_matrix_create(child->resource_3C->flags_10, child->object_04,
                    child->resource_3C->index_122, &child->handle_08);
        if (child->current_00 >= child->resource_3C->end_18) {
            if (child->resource_3C->duration_1A != 0) {
                child->progress_0C = lbl_8034869C /
                                     (f32)child->resource_3C->duration_1A +
                                     lbl_80348698;
            } else {
                child->progress_0C = lbl_80348698;
            }
        } else {
            child->progress_0C = lbl_80348698;
        }
        if (child->resource_3C->start_16C >= child->resource_3C->end_16E) {
            child->resource_3C->end_16E = child->resource_3C->threshold_16;
        }
        task->state_19 = 3;
        battle_vector_copy((u8 *)child->resource_3C + 0x134, &child->vector_28);
        child->matrix_38 = arena_allocate_tracked(*(s16 *)((u8 *)child->resource_3C + 0x146) * 0xC);
        if (child->matrix_38 == 0) {
            task->state_19 = 0xFA;
            break;
        }
        break;
    case 3:
        if (child->current_00 >= child->resource_3C->end_18 &&
            child->progress_0C < lbl_803486A0 &&
            child->current_00 < child->resource_3C->threshold_16) {
            child->progress_0C += lbl_8034869C /
                                  (f32)child->resource_3C->duration_1A;
            if (child->progress_0C > lbl_803486A0) {
                child->progress_0C = lbl_803486A0;
            }
        }
        if (child->current_00 >= child->resource_3C->threshold_16 &&
            child->resource_3C->start_14 < child->resource_3C->threshold_16) {
            if (child->resource_3C->duration_1C != 0) {
                f32 duration = (f32)child->resource_3C->duration_1C;
                f32 decrement = lbl_8034869C / duration;
                f32 progress = child->progress_0C;
                child->progress_0C = progress - decrement;
                if (child->progress_0C <= -1.0f) {
                    child->progress_0C = -1.0f;
                    task->state_19 = 0xFA;
                }
            } else {
                task->state_19 = 0xFA;
            }
        }
        if (child->handle_08 == 0) {
            battle_object_local_to_world((Vec3f *)((u8 *)child->resource_3C + 0x128),
                        &child->vector_10, child->object_04);
        } else {
            battle_point_transform_optional((Vec3f *)((u8 *)child->resource_3C + 0x128),
                        &child->vector_10, child->handle_08);
        }
        battle_object_local_to_world(&child->vector_28, &child->vector_1C,
                    child->object_04);
        if (child->current_00 >= child->resource_3C->start_16C &&
            child->current_00 < child->resource_3C->end_16E) {
            child->vector_28.x += child->resource_3C->offset_160;
            child->vector_28.y += child->resource_3C->offset_164;
            child->vector_28.z += child->resource_3C->offset_168;
        }
        child->result_34 = battle_effect_keyframe_value(child->index_02,
                                       (u8 *)child->resource_3C + 0x1E,
                                       *(s16 *)((u8 *)child->resource_3C + 0x11E),
                                       *(s16 *)((u8 *)child->resource_3C + 0x120));
        {
            BattleBeamEffectTaskContext context;
            battle_vector_copy(&child->vector_10, &context.first);
            battle_vector_copy(&child->vector_1C, &context.second);
            context.result = child->result_34;
            context.snapshot_value = *(void **)(payload->snapshot_00 + 8);
            context.value_2C = child->resource_3C->value_140;
            context.count_30 = child->resource_3C->count_146;
            context.count_32 = child->resource_3C->count_148;
            context.value_34 = child->resource_3C->value_14C;
            context.value_38 = child->resource_3C->value_150;
            context.value_3C = child->resource_3C->value_154;
            context.value_40 = child->resource_3C->value_158;
            context.value_44 = child->resource_3C->value_15C;
            context.flags = child->resource_3C->flags_10;
            context.alpha_48 = (u8)(s32)((lbl_803486A4 *
                                         (lbl_8034869C + child->progress_0C)));
            context.matrix_4C = child->matrix_38;
            context.multiplier_4A = child->index_02 *
                                   child->resource_3C->multiplier_170;
            battle_draw_wavy_line(&context.first);
        }
        child->index_02++;
        break;
    case 0xF9:
    case 0xFA:
        battle_mld_file_id_release(child->resource_3C->helper_08);
        if (child->matrix_38 != 0) {
            arena_free_list0_clone(child->matrix_38);
        }
        battle_effect_attachment_matrix_free(child->resource_3C->flags_10, child->object_04,
                    child->resource_3C->index_122, &child->handle_08);
        arena_free_list0_clone(child);
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

    child->current_00++;
    battle_command_task_abort_check(child->resource_3C, &task->state_19);
}

