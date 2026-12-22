typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct ControlledObject {
    u8 index_00;
    u8 pad_01[3];
    u8 status_04;
    u8 pad_05[0x55];
    u8 selected_5A;
    u8 pad_5B[0x91];
    u32 flags_EC;
    u32 flags_F0;
    u8 pad_F4[0x60];
    void *resource_154;
} ControlledObject;

typedef struct NestedPayload {
    u8 pad_00[0x4C];
    ControlledObject *object_4C;
} NestedPayload;

typedef struct NestedTask {
    u8 pad_00[0x24];
    NestedPayload *payload_24;
} NestedTask;

typedef struct Payload {
    u16 frame_00;
    u8 pad_02[2];
    NestedTask *owner_04;
    void *transform_08;
    s8 occupied_0C[14];
    s16 argument_1A;
    s16 argument_1C;
    u8 pad_1E[2];
    s32 triggered_20;
    u8 pad_24[6];
    s16 sync_flags_2A;
    u8 pad_2C[8];
    s32 options_34;
    s16 start_38;
    s16 end_3A;
    s16 resource_value_3C;
    u8 pad_3E[2];
    Vec3 position_40;
    Vec3 velocity_4C;
    u32 flags_58;
} Payload;

typedef struct Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    Payload *payload_24;
} Task;

typedef struct Globals {
    u8 pad_00[0x1C4];
    u32 queued_1C4;
    u8 pad_1C8[4];
    u32 flags_1CC;
} Globals;

typedef struct VisibilityState {
    u8 pad_00[0x3C];
    u32 flags_3C;
} VisibilityState;

extern Globals battle_state;
typedef struct VisibilityObject {
    u8 unknown_00[0x24];
    VisibilityState *payload_24;
} VisibilityObject;

extern VisibilityObject *battle_debug_root;
extern u32 battle_debug_flags;
extern f32 lbl_803486DC;
extern f32 lbl_803486E0;
extern f32 lbl_803486E4;

extern void battle_characters_clear_control_flag(void);
extern void battle_actor_effective_mode(NestedTask *owner, s16 *first, s16 *second);
extern void *arena_allocate_tracked(s32 size);
extern s32 battle_motion_matrix_push(void *destination, void *source, u16 value, u8 mode);
extern void battle_vector_copy(void *source, void *destination);
extern void battle_point_transform_optional(void *source, void *destination, void *transform);
extern void battle_object_local_to_world(void *source, void *destination, void *context);
extern s32 battle_grid_character_at(Vec3 *position, s8 mode);
extern void battle_draw_axis_marker(void *destination, s32 value, s32 radius);
extern s32 battle_point_xz_within_67_5(Vec3 *position);
extern s32 battle_actor_state_byte_equals(s32 index, NestedTask *owner);
extern s32 battle_characters_on_opposite_sides(s32 index, NestedTask *owner);
extern NestedTask *battle_character_find_by_id_or_first(u8 index);
extern s32 battle_character_start_action_motion(NestedTask *object, s32 action, s32 slot);
extern void battle_object_prepare_update(NestedTask *owner, s16 first, s16 second,
                        s32 helper_flag);
extern void battle_character_finish_history_entry(ControlledObject *object);
extern void battle_motion_matrix_remove_by_node(void *destination, void *source, u16 value);
extern void arena_free_list0_clone(void *value);

static inline void activate_selected(Payload *payload,
                                     ControlledObject *controlled,
                                     s32 helper_flag)
{
    if ((payload->flags_58 & 0x400U) != 0) {
        NestedTask *object;
        ControlledObject *state;

        object = battle_character_find_by_id_or_first(
            payload->owner_04->payload_24->object_4C->selected_5A);
        state = object->payload_24->object_4C;
        state->flags_F0 |= 0x00400000U;
        state->flags_EC |= 1U;
        if (battle_character_start_action_motion(object, 0x20, -1) == 0 &&
            battle_character_start_action_motion(object, 0x0B, -1) == 0) {
            state->flags_EC &= ~1U;
        }
    } else {
        controlled->flags_EC |= 0x80U;
        battle_object_prepare_update(payload->owner_04, payload->argument_1A,
                    payload->argument_1C, helper_flag);
        controlled->flags_EC &= ~0x80U;
    }
}

static inline void accept_index(Task *task, Payload *payload,
                                ControlledObject *controlled, s32 index,
                                s32 helper_flag)
{
    payload->occupied_0C[(s8)index] = 1;
    controlled->selected_5A = index;
    if (battle_actor_state_byte_equals(index, payload->owner_04) != 0) {
        if ((payload->flags_58 & 0x4000U) == 0) {
            task->state_19 = 0xFA;
        }
        activate_selected(payload, controlled, helper_flag);
        payload->triggered_20 = 1;
    } else if ((payload->flags_58 & 0x2000U) != 0 &&
               battle_characters_on_opposite_sides(index, payload->owner_04) != 0) {
        activate_selected(payload, controlled, helper_flag);
    }
}

void battle_target_sweep_task(Task *task)
{
    Payload *payload;
    ControlledObject *controlled;
    s16 iteration;
    s32 count;
    s32 index;
    s32 helper_flag;
    s32 search_count;

    payload = task->payload_24;
    controlled = payload->owner_04->payload_24->object_4C;
    helper_flag = 0;
    search_count = 1;

    if ((payload->options_34 & 0x400U) != 0) {
        helper_flag = 1;
    }

    switch (task->state_19) {
    case 0:
        controlled->flags_EC |= 0x00080000U;
        controlled->flags_EC |= 0x00040000U;
        battle_characters_clear_control_flag();
        battle_actor_effective_mode(payload->owner_04, &payload->argument_1A,
                    &payload->argument_1C);
        task->state_19 = 1;
        /* fall through */

    case 1:
        if (payload->frame_00 < payload->start_38) {
            break;
        }
        task->state_19 = 2;
        switch (payload->options_34 & 0xF) {
        case 2:
            payload->transform_08 = arena_allocate_tracked(0x40);
            battle_motion_matrix_push(payload->transform_08, controlled->resource_154,
                        (u16)payload->resource_value_3C, 0);
            break;
        }
        break;

    case 2:
        if ((payload->flags_58 & 0x1000U) != 0) {
            search_count = 3;
        } else if ((payload->flags_58 & 0x800U) != 0) {
            search_count = 5;
        }

        count = search_count;
        for (iteration = 0; iteration < (s16)search_count; iteration++) {
            Vec3 transformed;
            Vec3 probe;

            battle_vector_copy(&payload->position_40, &probe);
            switch (iteration) {
            case 1:
                probe.x += lbl_803486DC;
                break;
            case 2:
                probe.x -= lbl_803486DC;
                break;
            case 3:
                battle_vector_copy(&payload->position_40, &probe);
                probe.x -= lbl_803486E0;
                break;
            case 4:
                battle_vector_copy(&payload->position_40, &probe);
                probe.x += lbl_803486E0;
                break;
            }

            if (payload->transform_08 != 0) {
                battle_point_transform_optional(&probe, &transformed, payload->transform_08);
            } else {
                battle_object_local_to_world(&probe, &transformed, payload->owner_04);
            }
            index = battle_grid_character_at(&transformed, 0);

            if ((battle_debug_root != 0 &&
                 (battle_debug_root->payload_24->flags_3C & 0x40U) != 0) ||
                (battle_debug_flags & 0x20000000U) != 0) {
                battle_draw_axis_marker(&transformed, 0, 2);
            }

            if ((s8)index < 0) {
                Vec3 retry;

                battle_vector_copy(&probe, &retry);
                retry.x -= payload->velocity_4C.x * lbl_803486E4;
                retry.y -= payload->velocity_4C.y * lbl_803486E4;
                retry.z -= payload->velocity_4C.z * lbl_803486E4;
                if (payload->transform_08 != 0) {
                    battle_point_transform_optional(&retry, &transformed, payload->transform_08);
                } else {
                    battle_object_local_to_world(&retry, &transformed, payload->owner_04);
                }
                index = battle_grid_character_at(&transformed, 0);
            }

            if (battle_point_xz_within_67_5(&transformed) == 0) {
                count--;
            }

            if ((s8)index >= 0 && (s8)index != (s8)controlled->index_00 &&
                payload->occupied_0C[(s8)index] == 0) {
                accept_index(task, payload, controlled, index, helper_flag);
                if ((payload->flags_58 & 0x8000U) != 0) {
                    task->state_19 = 0xFA;
                }
            }
        }

        if (payload->frame_00 < payload->end_3A || payload->end_3A == 0) {
            payload->position_40.x += payload->velocity_4C.x;
            payload->position_40.y += payload->velocity_4C.y;
            payload->position_40.z += payload->velocity_4C.z;
        }
        if ((s16)count > 0) {
            break;
        }
        if (payload->triggered_20 == 0) {
            index = controlled->status_04;
            if (payload->occupied_0C[(s8)index] == 0) {
                accept_index(task, payload, controlled, index, helper_flag);
            }
        }
        task->state_19 = 0xFA;
        break;

    case 4:
        if ((battle_state.flags_1CC & 0x20U) != 0) {
            task->state_19 = 1;
            payload->frame_00 = payload->start_38;
        }
        break;

    case 0xFA:
        battle_character_finish_history_entry(controlled);
        if (payload->transform_08 != 0) {
            battle_motion_matrix_remove_by_node(payload->transform_08, controlled->resource_154,
                        (u16)payload->resource_value_3C);
            arena_free_list0_clone(payload->transform_08);
        }
        task->flags_18 |= 0x40;
        battle_state.queued_1C4--;
        return;

    default:
        break;
    }

    payload->frame_00++;
    if ((payload->sync_flags_2A & 0x2000) != 0) {
        if ((s32)task->state_19 != 1) {
            battle_state.flags_1CC |= 0x10;
        }
        if ((battle_state.flags_1CC & 0x80) != 0 &&
            (battle_state.flags_1CC & 0x20) == 0) {
            switch (task->state_19) {
            case 1:
                task->state_19 = 4;
                break;
            }
        }
    }
}
