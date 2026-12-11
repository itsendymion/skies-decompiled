typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct RoutePathTaskNode {
    u8 pad_00[4];
    void *next_04;
} RoutePathTaskNode;

typedef struct RoutePathTaskModel {
    u8 pad_00[0x14];
    u32 flags_14;
} RoutePathTaskModel;

typedef struct RoutePathTaskScene {
    u8 pad_00[0x10];
    RoutePathTaskModel *model_10;
    u8 pad_14[0xC];
    RoutePathTaskNode *resource_20;
} RoutePathTaskScene;

typedef struct RoutePathTaskRoute {
    u8 pad_000[0x100];
    void *resource_100;
    u8 pad_104[0x68];
    s16 field_16C;
    s16 field_16E;
    u8 pad_170[0x18];
    u32 flags_188;
    u8 pad_18C[0x3C];
    RoutePathTaskScene *scene_1C8;
    u8 pad_1CC[0x3E];
    s16 next_state_20A;
    u8 pad_20C[0x40];
    f32 field_24C;
    f32 field_250;
    f32 field_254;
    u8 pad_258[4];
    void *buffer_25C;
    void *buffer_260;
    u8 pad_264[4];
    void *table_268;
} RoutePathTaskRoute;

typedef struct RoutePathTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[6];
    f32 depth_20;
    RoutePathTaskRoute *route_24;
} RoutePathTaskTask;

extern s32 fade_layer_object_shown(RoutePathTaskRoute *route);
extern void texture_cache_register_list(void *resource);
extern s32 texture_cache_release_list(void *table, s32 force);
extern void arena_free_list0_clone(void *value);
extern void route_task_release(RoutePathTaskTask *task);
extern void route_path_update(RoutePathTaskRoute *route);
extern void route_path_particles_spawn(RoutePathTaskTask *task, RoutePathTaskRoute *route);
extern s32 route_setup_packets_dispatch(RoutePathTaskRoute *route);
extern void route_path_install_default(RoutePathTaskRoute *route);
extern s32 actor_poll_sync_record(RoutePathTaskRoute *route);
extern void route_sequence_snap_points(RoutePathTaskTask *task, RoutePathTaskRoute *route);
extern void route_sequence_match_packet(RoutePathTaskTask *task, RoutePathTaskRoute *route);

static inline void step_sequence(RoutePathTaskTask *task, RoutePathTaskRoute *route)
{
    switch (actor_poll_sync_record(route)) {
    case 0:
        break;
    case 1:
        route_sequence_snap_points(task, route);
        break;
    case 2:
        route_sequence_match_packet(task, route);
        break;
    }
}

void route_path_task(RoutePathTaskTask *task)
{
    RoutePathTaskRoute *route = task->route_24;
    void *resource;

    if (fade_layer_object_shown(route) != 0) {
        route->flags_188 |= 2;
    } else {
        route->flags_188 &= ~2U;
    }
    switch (task->state_19) {
    case 0:
        resource = route->scene_1C8->resource_20;
        if (resource != 0) {
            if (((RoutePathTaskNode *)resource)->next_04 == 0) {
                resource = route->resource_100;
            }
        } else {
            resource = route->resource_100;
        }
        route->table_268 = resource;
        if (resource != 0) {
            texture_cache_register_list(resource);
        }
        route->field_16C = 1;
        route->field_16E = 1;
        route->field_250 = 0.0f;
        route->field_254 = 0.0f;
        route->field_24C = 0.0f;
        route->buffer_25C = 0;
        route->buffer_260 = 0;
        route_setup_packets_dispatch(route);
        step_sequence(task, route);
        if (task->state_19 == 0) {
            if (route->buffer_25C != 0) {
                task->state_19 = 1;
            } else {
                route_path_install_default(route);
                task->state_19 = (route->buffer_25C != 0) ? 1 : 5;
            }
        }
        task->depth_20 = -200.0f;
        route->scene_1C8->model_10->flags_14 |= 1;
        break;
    case 1:
        route_path_update(route);
        route_path_particles_spawn(task, route);
        step_sequence(task, route);
        break;
    case 2:
        step_sequence(task, route);
        route->flags_188 &= ~2U;
        break;
    case 3:
        task->state_19 = 4;
    case 4:
        route_path_update(route);
        if ((route->flags_188 & 8) == 0) {
            task->state_19 = route->next_state_20A;
        }
        if (task->state_19 != 2) {
            route_path_particles_spawn(task, route);
        }
        break;
    case 5:
    case 0xFE:
        break;
    default:
        if (route->table_268 != 0) {
            texture_cache_release_list(route->table_268, 0);
        }
        if (route->buffer_25C != 0) {
            arena_free_list0_clone(route->buffer_25C);
        }
        if (route->buffer_260 != 0) {
            arena_free_list0_clone(route->buffer_260);
        }
        route_task_release(task);
        break;
    }
}
