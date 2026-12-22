typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct ShipRouteResourceTaskInner {
    u32 kind_00;
    u8 pad_04[0x20];
    u32 value_24;
    u8 pad_28[0x10];
    u32 value_38;
    u8 pad_3c[0x10];
    f32 value_4c;
    f32 value_50;
    f32 value_54;
    f32 value_58;
} ShipRouteResourceTaskInner;

typedef struct ShipRouteResourceTaskSubsystem {
    u8 pad_00[0x10];
    ShipRouteResourceTaskInner *inner_10;
} ShipRouteResourceTaskSubsystem;

typedef struct ShipRouteResourceTaskData {
    u8 pad_000[0x1C8];
    ShipRouteResourceTaskSubsystem *subsystem_1C8;
    u8 pad_1CC[0x40];
    u32 value_20C;
    u32 value_210;
    u8 pad_214[0x48];
    u32 value_25C;
    u8 pad_260[0x0C];
    u8 flag_26C;
} ShipRouteResourceTaskData;

typedef struct ShipRouteResourceTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    ShipRouteResourceTaskData *data_24;
} ShipRouteResourceTaskTask;

extern s32 ship_route_finished;
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void ship_rope_trail_init(ShipRouteResourceTaskData *data);
extern void actor_script_state_create(ShipRouteResourceTaskTask *task);
extern s32 actor_poll_sync_record(ShipRouteResourceTaskData *data);
extern void ship_rope_trail_reset(ShipRouteResourceTaskData *data);
extern void ship_rope_trail_step(ShipRouteResourceTaskData *data);
extern void actor_script_state_free(ShipRouteResourceTaskData *data);
extern void arena_free_list0(void *resource);
extern void route_task_release(ShipRouteResourceTaskTask *task);

void ship_route_resource_task(ShipRouteResourceTaskTask *task)
{
    ShipRouteResourceTaskData *data = task->data_24;
    ShipRouteResourceTaskInner *inner;

    switch (task->state_19) {
    case 0:
    case 0xFE:
        data->value_25C = (u32)arena_allocate_counted_list0(1, 0x744);
        ship_rope_trail_init(data);
        ship_route_finished = 0;
        data->flag_26C = 1;
        actor_script_state_create(task);
        inner = data->subsystem_1C8->inner_10;
        if (inner->kind_00 < 0x16) {
            task->state_19 = 4;
            break;
        }
        data->value_20C = inner->value_24;
        data->value_210 = data->subsystem_1C8->inner_10->value_38;
        task->state_19 = 1;
    case 1:
        task->state_19 = 2;
        break;
    case 2:
        if (ship_route_finished == 1) {
            task->state_19 = 0x96;
            ship_rope_trail_reset(data);
            ship_route_finished = 0;
        }
        switch (actor_poll_sync_record(data)) {
        case 1:
            ship_rope_trail_reset(data);
            break;
        case 2:
            task->state_19 = 1;
            break;
        }
        ship_rope_trail_step(data);
        break;
    case 3:
    case 0xFF:
        actor_script_state_free(data);
        if (data->value_25C != 0) {
            arena_free_list0((void *)data->value_25C);
            data->value_25C = 0;
        }
        route_task_release(task);
        break;
    case 4: {
        ShipRouteResourceTaskSubsystem *subsystem = data->subsystem_1C8;
        ShipRouteResourceTaskInner *inner4 = subsystem->inner_10;

        if (inner4->kind_00 < 0x16) {
            break;
        }
        task->state_19 = 1;
        data->value_20C = data->subsystem_1C8->inner_10->value_24;
        data->value_210 = data->subsystem_1C8->inner_10->value_38;
        inner4->value_4c = 0.06f;
        inner4->value_50 = 0.0f;
        inner4->value_54 = 0.75f;
        inner4->value_58 = 1.0f;
        break;
    }
    case 0x96:
        ship_route_finished = 0;
        ship_rope_trail_reset(data);
        ship_rope_trail_step(data);
        if (actor_poll_sync_record(data) == 2) {
            task->state_19 = 1;
        }
        break;
    case 0x97:
        if (ship_route_finished == 0) {
            task->state_19 = 2;
        }
        ship_route_finished = 0;
        ship_rope_trail_reset(data);
        ship_rope_trail_step(data);
        if (actor_poll_sync_record(data) == 2) {
            task->state_19 = 1;
        }
        break;
    default:
        break;
    }
}
