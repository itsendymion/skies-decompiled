typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Snapshot {
    u8 pad_00[0x08];
    u32 field_08;
    u8 pad_0C[0x10];
    Vec3f position_1C;
    u8 pad_28[0x24];
} Snapshot;

typedef struct CallbackRecord {
    u32 words[4];
} CallbackRecord;

typedef struct Emitter {
    s16 current_00;
    s16 tick_02;
    void *owner_04;
    void *transform_08;
    Vec3f position_0C;
    Vec3f direction_18;
    u8 mode_24;
    u8 pad_25[3];
    CallbackRecord callback_28;
    u32 flags_38;
    s16 end_3C;
    s16 child_value_3E;
    s16 child_index_40;
    u8 pad_42[2];
    Vec3f velocity_44;
    Vec3f base_50;
    s16 spawn_count_5C;
    s16 random_delay_5E;
    s16 effect_axis_60;
    u8 pad_62[2];
    f32 phase_divisor_64;
    f32 effect_amount_68;
    f32 child_value_6C;
    Vec3f direction_scale_70;
    Vec3f child_motion_7C;
    u8 child_blob_88[0x100];
    s16 blob_tail_188;
    s16 blob_tail_18A;
} Emitter;

typedef struct Payload {
    Snapshot snapshot_00;
    Emitter *emitter_4C;
    u32 registered_50;
    s32 status_54;
} Payload;

typedef struct Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    Payload *payload_24;
} Task;

typedef struct ChildState {
    s16 current_00;
    s16 delay_02;
    s16 end_04;
    u8 pad_06[2];
    Vec3f position_08;
    Vec3f direction_14;
    Vec3f pad_vector_20;
    f32 motion_2C;
    f32 scale_30;
    f32 initial_34;
    u32 snapshot_field_38;
    u8 pad_3C[4];
    u32 flags_40;
    u32 context_flags_44;
    u8 phase_48;
    u8 phase_limit_49;
    s16 pad_4A;
    s16 child_value_4C;
    u8 pad_4E[2];
    f32 value_50;
    u8 pad_54[0x44];
    f32 effect_x_98;
    f32 effect_y_9C;
    f32 effect_z_A0;
    u8 pad_A4[0x30];
    u8 blob_D4[0x100];
    s16 blob_tail_1D4;
    s16 blob_tail_1D6;
    u8 pad_1D8[4];
    u32 helper_1DC;
    CallbackRecord callback_1E0;
} ChildState;

typedef struct ChildPayload {
    Snapshot snapshot_00;
    ChildState *state_4C;
    void *resource_50;
    s32 status_54;
} ChildPayload;

typedef struct ChildTask {
    u8 pad_00[0x24];
    ChildPayload *payload_24;
} ChildTask;

typedef struct Globals {
    u8 pad_00[0x1C4];
    s32 queued_1C4;
} Globals;

extern Globals battle_state;
extern const f32 lbl_80348638;
extern const f32 lbl_8034863C;
extern const f32 lbl_80348648;
extern const f32 lbl_80348680;

extern void battle_falling_particle_task(void *task);
extern void battle_bouncing_debris_task(void *task);
extern s32 battle_mld_add_reference(u32 value);
extern s32 battle_mld_file_id_release(u32 value);
extern s32 battle_command_task_abort_check(CallbackRecord *record, u8 *state);
extern void battle_effect_attachment_matrix_create(u32 flags, void *owner, s32 index, void **transform);
extern void battle_point_transform_optional(Vec3f *source, Vec3f *destination, void *transform);
extern void battle_vector_subtract(Vec3f *first, Vec3f *second, Vec3f *difference);
extern void battle_vector_copy(Vec3f *source, Vec3f *destination);
extern ChildTask *battle_task_node_create_counted(void (*callback)(void *));
extern void arena_allocate_filled(void *pointer, s32 size, s32 value);
extern s32 game_rand(void);
extern void battle_motion_matrix_remove_by_node(void *source, void *destination, u16 index);
extern void arena_free_list0_clone(void *value);
extern void *memcpy(void *destination, const void *source, u32 size);

void battle_particle_burst_emitter_task(Task *task)
{
    Payload *payload = task->payload_24;
    Emitter *emitter = payload->emitter_4C;
    Vec3f candidate_1;
    Vec3f candidate_0;
    Vec3f candidate_2;
    Vec3f difference_2;
    Vec3f candidate_3;
    Vec3f difference_3;
    void *cleanup_owner;
    s16 cleanup_child_index;
    u32 cleanup_flags;

    switch (task->state_19) {
    case 0:
        battle_mld_add_reference(emitter->callback_28.words[2]);
        task->state_19 = 1;
        task->payload_24->registered_50 = emitter->callback_28.words[2];
        task->payload_24->status_54 = -1;
        /* fall through */
    case 1:
        task->state_19 = 2;
        switch (emitter->flags_38 & 0xF) {
        case 3:
            emitter->flags_38 &= ~0xFU;
            break;
        default:
            break;
        }
        battle_effect_attachment_matrix_create(emitter->flags_38, emitter->owner_04,
                    emitter->child_index_40, &emitter->transform_08);
        emitter->mode_24 = 0xFF;
        break;

    case 2:
        if (emitter->current_00 < emitter->end_3C) {
            break;
        }

        switch (emitter->flags_38 & 0xF) {
        case 1:
            battle_vector_copy(&emitter->velocity_44, &payload->snapshot_00.position_1C);
            battle_vector_copy(&emitter->base_50, &emitter->position_0C);
            battle_vector_copy(&emitter->base_50, &candidate_0);
            candidate_0.x *= lbl_80348648;
            battle_vector_copy(&candidate_0, &candidate_1);
            if ((emitter->flags_38 & 0x00080000) != 0) {
                f32 swap = candidate_0.x;
                candidate_0.x = candidate_0.z;
                candidate_0.z = swap;
                battle_vector_copy(&candidate_0, &candidate_2);
                candidate_0.z *= lbl_80348648;
                battle_vector_copy(&candidate_0, &candidate_3);
            }

            emitter->position_0C.x += emitter->velocity_44.x;
            candidate_3.x += emitter->velocity_44.x;
            candidate_1.x += emitter->velocity_44.x;
            candidate_2.x += emitter->velocity_44.x;
            emitter->position_0C.y += emitter->velocity_44.y;
            candidate_3.y += emitter->velocity_44.y;
            candidate_1.y += emitter->velocity_44.y;
            candidate_2.y += emitter->velocity_44.y;
            emitter->position_0C.z += emitter->velocity_44.z;
            candidate_3.z += emitter->velocity_44.z;
            candidate_1.z += emitter->velocity_44.z;
            candidate_2.z += emitter->velocity_44.z;
            break;

        default:
            battle_point_transform_optional(&emitter->velocity_44,
                        &payload->snapshot_00.position_1C,
                        emitter->transform_08);
            battle_point_transform_optional(&emitter->base_50, &emitter->position_0C,
                        emitter->transform_08);
            battle_vector_copy(&emitter->base_50, &candidate_0);
            candidate_0.x *= lbl_80348648;
            battle_point_transform_optional(&candidate_0, &candidate_1, emitter->transform_08);
            if ((emitter->flags_38 & 0x00080000) != 0) {
                f32 swap = candidate_0.x;
                candidate_0.x = candidate_0.z;
                candidate_0.z = swap;
                battle_point_transform_optional(&candidate_0, &candidate_2, emitter->transform_08);
                candidate_0.z *= lbl_80348648;
                battle_point_transform_optional(&candidate_0, &candidate_3, emitter->transform_08);
            }
            break;
        }
        task->state_19 = 3;
        /* fall through */

    case 3: {
        s16 i;

        task->state_19 = 0xFA;
        if (emitter->transform_08 == 0 && (emitter->flags_38 & 0xF) != 1) {
            break;
        }

        battle_vector_subtract(&payload->snapshot_00.position_1C,
                    &emitter->position_0C, &emitter->direction_18);
        battle_vector_subtract(&payload->snapshot_00.position_1C,
                    &candidate_1, &candidate_0);
        if ((emitter->flags_38 & 0x00080000) != 0) {
            battle_vector_subtract(&payload->snapshot_00.position_1C,
                        &candidate_2, &difference_2);
            battle_vector_subtract(&payload->snapshot_00.position_1C,
                        &candidate_3, &difference_3);
        }

        for (i = 0; i < emitter->spawn_count_5C; i++) {
            ChildTask *child_task;
            ChildState *child;

            if ((emitter->flags_38 & 0x200) != 0) {
                child_task = battle_task_node_create_counted(battle_bouncing_debris_task);
            } else {
                child_task = battle_task_node_create_counted(battle_falling_particle_task);
            }
            arena_allocate_filled(&child_task->payload_24, 0x58, 0);
            arena_allocate_filled(&child_task->payload_24->state_4C, 0x1F0, 0);
            child_task->payload_24->snapshot_00 = payload->snapshot_00;
            child = child_task->payload_24->state_4C;

            child->snapshot_field_38 = payload->snapshot_00.field_08;
            battle_vector_copy(&payload->snapshot_00.position_1C, &child->position_08);
            child->callback_1E0 = emitter->callback_28;
            child->context_flags_44 = emitter->flags_38;

            if ((emitter->flags_38 & 0x00080000) != 0) {
                switch (game_rand() % 4) {
                case 0: battle_vector_copy(&emitter->direction_18, &child->direction_14); break;
                case 1: battle_vector_copy(&candidate_0, &child->direction_14); break;
                case 2: battle_vector_copy(&difference_2, &child->direction_14); break;
                case 3: battle_vector_copy(&difference_3, &child->direction_14); break;
                }
            } else if ((game_rand() % 2) != 0) {
                battle_vector_copy(&emitter->direction_18, &child->direction_14);
            } else {
                battle_vector_copy(&candidate_0, &child->direction_14);
            }

            child->direction_14.x *= emitter->direction_scale_70.x;
            child->direction_14.y *= emitter->direction_scale_70.y;
            child->direction_14.z *= emitter->direction_scale_70.z;
            child->direction_14.x *=
                lbl_8034863C * (f32)game_rand();
            child->direction_14.y *=
                lbl_8034863C * (f32)game_rand();
            child->direction_14.z *=
                lbl_8034863C * (f32)game_rand();

            child->motion_2C = emitter->child_motion_7C.x;
            child->scale_30 = emitter->child_motion_7C.y;
            child->initial_34 = emitter->child_motion_7C.z;
            if ((emitter->flags_38 & 0x00008000) == 0) {
                child->flags_40 = 0xA0000000;
                child->child_value_4C = 3;
            }
            if ((emitter->flags_38 & 0x20000000) != 0) {
                child->flags_40 |= 0x10000000U;
            }

            if (emitter->random_delay_5E == 0) {
                child->delay_02 = 0;
            } else {
                child->delay_02 = game_rand() % emitter->random_delay_5E;
            }
            child->end_04 = emitter->child_value_3E;
            child->phase_48 = 0xFF;
            if (lbl_80348638 != emitter->phase_divisor_64) {
                child->phase_limit_49 =
                    (u8)(s32)(lbl_80348680 / emitter->phase_divisor_64);
            } else {
                child->phase_limit_49 = 5;
            }
            child->blob_tail_1D4 = emitter->blob_tail_188;
            child->blob_tail_1D6 = emitter->blob_tail_18A;
            memcpy(child->blob_D4, emitter->child_blob_88, 0x100);

            if ((emitter->flags_38 & 0x200) != 0) {
                switch (emitter->effect_axis_60) {
                case 0:
                    child->flags_40 |= 0x02000000U;
                    child->effect_x_98 = emitter->effect_amount_68;
                    break;
                case 1:
                    child->flags_40 |= 0x01000000U;
                    child->effect_y_9C = emitter->effect_amount_68;
                    break;
                case 2:
                    child->flags_40 |= 0x00800000U;
                    child->effect_z_A0 = emitter->effect_amount_68;
                    break;
                case 3:
                    child->flags_40 |= 0x00400000U;
                    switch (game_rand() % 3) {
                    case 0: child->effect_x_98 = emitter->effect_amount_68; break;
                    case 1: child->effect_y_9C = emitter->effect_amount_68; break;
                    case 2: child->effect_z_A0 = emitter->effect_amount_68; break;
                    }
                    break;
                }
            }
            child->value_50 = emitter->child_value_6C;
            child->helper_1DC = emitter->callback_28.words[2];
        }
        break;
    }

    case 0xF9:
    case 0xFA:
        cleanup_child_index = emitter->child_index_40;
        cleanup_owner = emitter->owner_04;
        cleanup_flags = emitter->flags_38;
        if (emitter->transform_08 != 0) {
            switch (cleanup_flags & 0xF) {
            case 0:
            case 4:
            case 5:
                break;
            default:
                battle_motion_matrix_remove_by_node(emitter->transform_08,
                    *(void **)((u8 *)*(void **)((u8 *)*(void **)
                        ((u8 *)cleanup_owner + 0x24) + 0x4C) + 0x154),
                    (u16)cleanup_child_index);
                break;
            }
            arena_free_list0_clone(emitter->transform_08);
        }
        battle_mld_file_id_release(emitter->callback_28.words[2]);
        arena_free_list0_clone(emitter);
        task->flags_18 |= 0x40;
        battle_state.queued_1C4--;
        return;
    }

    emitter->current_00++;
    battle_command_task_abort_check(&emitter->callback_28, &task->state_19);
}
