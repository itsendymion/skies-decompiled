typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

enum { FN800D6618_COMMAND_MODE = 2 };

typedef struct TriggerObjectStepTask TriggerObjectStepTask;
typedef struct TriggerObjectStepState TriggerObjectStepState;
typedef struct TriggerObjectStepResource TriggerObjectStepResource;
typedef struct TriggerObjectStepGroup TriggerObjectStepGroup;
typedef struct TriggerObjectStepEntry {
    s32 kind_00;
    s32 identifier_04;
    u8 reserved_08[0x1C];
    u32 event_24;
} TriggerObjectStepEntry;

struct TriggerObjectStepTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    TriggerObjectStepState *state_24;
};

struct TriggerObjectStepResource {
    u8 pad_00[4];
    TriggerObjectStepResource *field_04;
    u8 pad_08[0x0C];
    s16 field_14;
    u16 field_16;
};

struct TriggerObjectStepGroup {
    u8 pad_00[0x10];
    TriggerObjectStepEntry *resource_10;
};

struct TriggerObjectStepState {
    u8 pad_000[0x38];
    f32 vector_038[3];
    u8 pad_044[0xC0];
    u8 transform_104[0xB0];
    void *resource_1B4;
    u8 pad_1B8[4];
    TriggerObjectStepResource *resource_1BC;
    u8 pad_1C0[8];
    TriggerObjectStepGroup *group_1C8;
};

typedef struct TriggerObjectStepGlobal {
    u8 pad_000[0x1BC];
    TriggerObjectStepResource *resource_1BC;
} TriggerObjectStepGlobal;

typedef struct TriggerObjectStepCommand {
    f32 value_00;
    f32 value_04;
    f32 value_08;
    u8 pad_0C[0x0C];
    f32 value_18;
    s32 value_1C;
    s32 value_20;
    f32 value_24;
    u32 value_28;
    u32 value_2C;
} TriggerObjectStepCommand;

extern TriggerObjectStepGlobal *player_actor;
extern const f32 lbl_803494F8;
extern const f32 lbl_803494FC;
extern const f32 lbl_80349500;

extern TriggerObjectStepResource *collision_resource_find(u32 first, u16 second);
extern int field_record_remove(u32 kind, u32 id, u32 value);
extern void words_copy_block(void *destination, const void *source, s32 size);
extern void resource_carry_point_two(void *destination, void *source, void *transform);
extern int words_blocks_equal(const void *left, const void *right, s32 count);
extern void collision_list_update_world(TriggerObjectStepResource *resource);
extern int collision_lists_touch(TriggerObjectStepResource *left, TriggerObjectStepResource *right);
extern TriggerObjectStepResource *collision_list_find_touching_id(u16 id, TriggerObjectStepResource *excluded);
extern void route_nodes_order_by_distance(TriggerObjectStepResource *left, TriggerObjectStepResource *right);
extern void field_message_post(u32 type, u32 id, u32 value, u32 extra);
extern s32 script_object_queue_path_follow(u32 first, u32 second, const void *command, ...);
extern int script_task_queue_tag0d(u32 identifier);
extern int actor_has_script_target(TriggerObjectStepGlobal *global);
extern void route_task_release(TriggerObjectStepTask *task);

void trigger_object_step(TriggerObjectStepTask *task)
{
    TriggerObjectStepTask *object;
    TriggerObjectStepState *state;
    TriggerObjectStepResource *resource;
    TriggerObjectStepEntry *entry;

    object = task;

    state = object->state_24;
    resource = state->resource_1BC;

    switch (object->state_19) {
    case 0: {
        int active = 0;

        if (state->group_1C8 != 0) {
            entry = state->group_1C8->resource_10;

            if (entry->kind_00 >= 9) {
                if ((s32)entry->identifier_04 >= 0) {
                    state->resource_1B4 =
                        collision_resource_find(0xFFFF, (u16)entry->identifier_04);
                }
                if (state->resource_1BC != 0) {
                    state->resource_1BC->field_16 = 0;
                    active = 1;
                }
            }
        }
        if (active != 0) {
            object->state_19 = 2;
        } else {
            object->state_19 = 7;
        }
        break;
    }

    case 1:
        field_record_remove(8, state->group_1C8->resource_10->event_24, 0x50000);
        object->state_19 = 2;

    case 2:
        if (state->resource_1B4 != 0) {
            words_copy_block(state->transform_104, state->vector_038, 0x0C);
            resource_carry_point_two(state->vector_038, state->vector_038, state->resource_1B4);
            if (words_blocks_equal(state->transform_104, state->vector_038, 0x0C) == 0) {
                collision_list_update_world(state->resource_1BC);
            }
        }

        if (resource->field_16 == 0) {
            if (player_actor != 0 && player_actor->resource_1BC != 0 &&
                collision_lists_touch(resource, player_actor->resource_1BC) != 0) {
                TriggerObjectStepResource *candidate = collision_list_find_touching_id(0x15, resource);
                if (candidate != 0 &&
                    collision_lists_touch(candidate, player_actor->resource_1BC) != 0) {
                    route_nodes_order_by_distance(resource, candidate);
                }
            }
        }

        if (resource->field_16 == 0) {
            break;
        }

        resource->field_14 = -0x8000;
        if (resource->field_16 == 1) {
            TriggerObjectStepCommand command;

            entry = state->group_1C8->resource_10;
            field_message_post(8, entry->event_24, 0x40000, 0);
            command.value_00 = state->vector_038[0];
            command.value_04 = lbl_803494F8;
            command.value_08 = state->vector_038[2];
            command.value_18 = lbl_803494FC;
            command.value_1C = FN800D6618_COMMAND_MODE;
            command.value_20 = 0x7FFFFFFF;
            command.value_24 = lbl_80349500;
            command.value_28 = entry->identifier_04;
            command.value_2C = 1;
            script_object_queue_path_follow(-1, 1, &command);
            script_task_queue_tag0d(0xFFFFFFFF);
            object->state_19 = 3;
        } else {
            object->state_19 = 6;
        }
        break;

    case 3:
        field_record_remove(8, state->group_1C8->resource_10->event_24, 0x40000);
        object->state_19 = 4;

    case 4:
        if (actor_has_script_target(player_actor) == 0) {
            break;
        }
        object->state_19 = 5;
        break;

    case 5:
        if (actor_has_script_target(player_actor) != 0) {
            break;
        }
        resource = state->resource_1BC;
        resource->field_16 = 0;
        resource->field_14 = 0;
        resource->field_04->field_16 = 0;
        resource->field_04 = 0;
        field_message_post(8, state->group_1C8->resource_10->event_24, 0x50000, 0);
        object->state_19 = 1;
        break;

    case 6:
        if (resource->field_16 != 0) {
            break;
        }
        resource->field_14 = 0;
        object->state_19 = 2;
        break;

    case 7:
        break;
    case 0xFE:
        break;

    default:
        route_task_release(object);
        break;
    }
}
