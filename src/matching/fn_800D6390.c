typedef unsigned char u8;
typedef unsigned int u32;

typedef struct OverlayActorTaskResourceEntry {
    u8 pad_00[0x20];
    void *field_20;
} OverlayActorTaskResourceEntry;

typedef struct OverlayActorTaskState {
    u8 pad_000[0x1C];
    float value_01C;
    float value_020;
    float value_024;
    float value_028;
    u8 pad_02C[0xD4];
    void *resource_100;
    u8 pad_104[0x84];
    u32 flags_188;
    u8 pad_18C[0x3C];
    OverlayActorTaskResourceEntry *entry_1C8;
    u8 pad_1CC[0x9C];
    void *allocation_268;
} OverlayActorTaskState;

typedef struct OverlayActorTaskObject {
    u8 pad_00[0x19];
    u8 status_19;
    u8 pad_1A[6];
    float value_020;
    OverlayActorTaskState *state_24;
} OverlayActorTaskObject;

extern float lbl_803494CC;
extern float lbl_803494F0;
extern int object_textures_register(OverlayActorTaskState *state);
extern void overlay_allocate_quad(OverlayActorTaskState *state);
extern int actor_poll_sync_record(OverlayActorTaskState *state);
extern void object_commands_dispatch(OverlayActorTaskObject *object, void *resource, int mode);
extern void overlay_actor_draw_quad(OverlayActorTaskState *state);
extern int overlay_step_texture_table(OverlayActorTaskState *state);
extern int overlay_step_alpha_table(OverlayActorTaskState *state);
extern int overlay_step_colour_table(OverlayActorTaskState *state);
extern void arena_free_list0(void *allocation);
extern void route_task_release_models(OverlayActorTaskObject *object);
extern char overlay_actor_commands[];

void overlay_actor_task(OverlayActorTaskObject *object) {
    int active;
    OverlayActorTaskState *state;
    OverlayActorTaskState *task;
    int result;
    float initial_value;

    state = object->state_24;
    task = state;

    switch (object->status_19) {
    case 0:
        state->resource_100 = state->entry_1C8->field_20;
        if (!object_textures_register(state)) {
            state->resource_100 = 0;
        }
        initial_value = lbl_803494F0;
        state->value_028 = initial_value;
        state->value_024 = initial_value;
        state->value_020 = initial_value;
        state->value_01C = initial_value;
        overlay_allocate_quad(state);
        result = actor_poll_sync_record(state);
        switch (result) {
        case 0:
            object->status_19 = 1;
            break;
        case 1:
            object->status_19 = 2;
            break;
        case 2:
            object->status_19 = 1;
            break;
        default:
            break;
        }
        object->value_020 = lbl_803494CC;
        break;

    case 1:
        if (actor_poll_sync_record(task) == 1) {
            object->status_19 = 2;
        }
        break;

    case 2:
        object_commands_dispatch(object, &overlay_actor_commands, 3);
        object->status_19 = 3;
        /* fall through */
    case 3:
    {
        result = actor_poll_sync_record(task);
        if (result != 2) {
            active = 1;
            overlay_actor_draw_quad(task);
            if ((task->flags_188 & 1) != 0 && overlay_step_texture_table(task) == 3) {
                active = 0;
            }
            if ((task->flags_188 & 2) != 0 && overlay_step_alpha_table(task) == 3) {
                active = 0;
            }
            if ((task->flags_188 & 4) != 0 && overlay_step_colour_table(task) == 3) {
                active = 0;
            }
            if (!active) {
                object->status_19 = 1;
            }
        } else {
            object->status_19 = 1;
        }
        break;
    }

    case 0xFE:
        break;
    default:
        if (task->allocation_268 != 0) {
            arena_free_list0(task->allocation_268);
        }
        route_task_release_models(object);
        break;
    }
}
