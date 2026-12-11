typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteSpawnerSpawnFallingChildSpec {
    u8 pad_00[0x28];
    u32 depth_28;
    u32 speed_2C;
} RouteSpawnerSpawnFallingChildSpec;

typedef struct RouteSpawnerSpawnFallingChildController {
    u8 pad_00[0x10];
    RouteSpawnerSpawnFallingChildSpec *spec_10;
    u8 pad_14[0x34];
    f32 y_48;
} RouteSpawnerSpawnFallingChildController;

typedef struct RouteSpawnerSpawnFallingChildRoute {
    u8 pad_00[0x3C];
    f32 y_3C;
    u8 pad_40[0x1C];
    f32 velocity_5C;
    f32 velocity_60;
    f32 velocity_64;
    u8 pad_68[0x0C];
    s16 state_74;
    u8 pad_76[0xF8];
    s16 flag_16E;
    u8 pad_170[0x58];
    RouteSpawnerSpawnFallingChildController *controller_1C8;
    u8 pad_1CC[0x60];
    s16 slot_22C;
    u8 pad_22E[0x1E];
    f32 height_24C;
} RouteSpawnerSpawnFallingChildRoute;

typedef struct RouteSpawnerSpawnFallingChildRecord {
    u8 pad_00[0x178];
    u16 selector_178;
    u8 pad_17A[0x4E];
    void *backref_1C8;
} RouteSpawnerSpawnFallingChildRecord;

typedef struct RouteSpawnerSpawnFallingChildTask {
    u8 pad_00[0x24];
    void *record_24;
} RouteSpawnerSpawnFallingChildTask;

extern const f32 lbl_80349B34;
extern const f32 lbl_80349B38;

extern s32 route_has_controller(void *route);
extern s32 route_parameter_count_at_least(RouteSpawnerSpawnFallingChildRoute *route, s32 id);
extern RouteSpawnerSpawnFallingChildTask *route_task_spawn_with_object(void *allocator, void *kind, u16 selector, void *backref);
extern void route_falling_child_task(void);
extern void route_task_release(RouteSpawnerSpawnFallingChildTask *task);
extern void object_param_block_set_defaults(s32 value, RouteSpawnerSpawnFallingChildRoute *route);
extern void route_random_point_near_home(RouteSpawnerSpawnFallingChildRoute *route, void *output);

static inline f32 fn_801032C8_depth(RouteSpawnerSpawnFallingChildRoute *route)
{
    f32 depth = lbl_80349B34;

    if (route != 0 && route_parameter_count_at_least(route, 0xC) != 0) {
        depth = (f32)route->controller_1C8->spec_10->depth_28;
    }
    return depth;
}

static inline f32 fn_801032C8_height(RouteSpawnerSpawnFallingChildRoute *route)
{
    f32 base;
    f32 height;

    height = lbl_80349B34;
    if (route != 0) {
        if (route_has_controller(route) == 0) {
            height = route->y_3C;
        } else {
            base = route->controller_1C8->y_48;
            height = base - fn_801032C8_depth(route);
        }
    }
    return height;
}

static inline void fn_801032C8_reset(RouteSpawnerSpawnFallingChildRoute *route)
{
    f32 value;

    if (route == 0) {
        return;
    }
    route->flag_16E = 1;
    object_param_block_set_defaults(0, route);
    route->state_74 = 5;
    value = lbl_80349B34;
    route->velocity_5C = value;
    route->velocity_60 = value;
    route->velocity_64 = value;
    if (route_parameter_count_at_least(route, 0xC) != 0) {
        value = -(f32)route->controller_1C8->spec_10->speed_2C / lbl_80349B38;
    }
    route->velocity_60 = value;
    route_random_point_near_home(route, (u8 *)route + 0x38);
    route->height_24C = fn_801032C8_height(route);
}

RouteSpawnerSpawnFallingChildTask *route_spawner_spawn_falling_child(RouteSpawnerSpawnFallingChildTask *task, s32 index, s32 count)
{
    RouteSpawnerSpawnFallingChildRoute *route;
    RouteSpawnerSpawnFallingChildTask *child;

    child = 0;
    if (task != 0 && task->record_24 != 0 && route_has_controller(task->record_24) != 0 && index >= 0 &&
        count > 0) {
        child = route_task_spawn_with_object(task, route_falling_child_task, ((RouteSpawnerSpawnFallingChildRecord *)task->record_24)->selector_178,
                            ((RouteSpawnerSpawnFallingChildRecord *)task->record_24)->backref_1C8);
        if (child != 0) {
            if (child->record_24 == 0) {
                route_task_release(child);
            } else {
                if (index >= count) {
                    index %= count;
                }
                ((RouteSpawnerSpawnFallingChildRoute *)child->record_24)->slot_22C = index;
                route = child->record_24;
                if (route != 0) {
                    fn_801032C8_reset(route);
                }
            }
        }
    }
    return child;
}
