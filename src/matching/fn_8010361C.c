typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteSpawnerTaskSpec {
    u8 pad_00[0x28];
    u32 depth_28;
    u32 speed_2C;
    s32 count_30;
} RouteSpawnerTaskSpec;

typedef struct RouteSpawnerTaskController {
    u8 pad_00[0x10];
    RouteSpawnerTaskSpec *spec_10;
} RouteSpawnerTaskController;

typedef struct RouteSpawnerTaskChild {
    u8 pad_00[0x3C];
    f32 y_3C;
} RouteSpawnerTaskChild;

typedef struct RouteSpawnerTaskEntry {
    u8 pad_00[0x24];
    RouteSpawnerTaskChild *child_24;
} RouteSpawnerTaskEntry;

typedef struct RouteSpawnerTaskRoute {
    u8 pad_000[0x180];
    s32 timer_180;
    u8 pad_184[0x44];
    RouteSpawnerTaskController *controller_1C8;
    u8 pad_1CC[0x60];
    u16 next_22C;
    u16 count_22E;
    u8 pad_230[0x2C];
    RouteSpawnerTaskEntry **entries_25C;
} RouteSpawnerTaskRoute;

typedef struct RouteSpawnerTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    RouteSpawnerTaskRoute *route_24;
} RouteSpawnerTaskTask;

extern const f32 lbl_80349B34;
extern const f32 lbl_80349B38;

extern s32 route_parameter_count_at_least(RouteSpawnerTaskRoute *route, s32 id);
extern RouteSpawnerTaskEntry **menu_allocate_pointer_array(s32 count);
extern void menu_release_route_tasks(RouteSpawnerTaskEntry **entries, s32 count);
extern void menu_free_optional_block(void *resource);
extern RouteSpawnerTaskEntry *route_spawner_spawn_falling_child(RouteSpawnerTaskTask *task, s32 index, s32 count);
extern f32 math_round_away_from_zero(f32 value);
extern s32 actor_poll_sync_record(RouteSpawnerTaskRoute *route);
extern void route_task_release(RouteSpawnerTaskTask *task);

static inline s32 route_count(RouteSpawnerTaskRoute *route)
{
    s32 count = 0;

    if (route_parameter_count_at_least(route, 0xC) != 0) {
        count = route->controller_1C8->spec_10->count_30;
    }
    return count;
}

static inline f32 route_speed(RouteSpawnerTaskRoute *route)
{
    f32 speed = lbl_80349B34;

    if (route_parameter_count_at_least(route, 0xC) != 0) {
        speed = -(f32)route->controller_1C8->spec_10->speed_2C / lbl_80349B38;
    }
    return speed;
}

static inline f32 route_depth(RouteSpawnerTaskRoute *route)
{
    f32 depth = lbl_80349B34;

    if (route != 0 && route_parameter_count_at_least(route, 0xC) != 0) {
        depth = (f32)route->controller_1C8->spec_10->depth_28;
    }
    return depth;
}

static inline s32 spawn_interval(RouteSpawnerTaskRoute *route)
{
    s32 frames = 0;

    if (route_parameter_count_at_least(route, 0xC) != 0) {
        f32 speed = route_speed(route);
        f32 depth = route_depth(route);

        if (lbl_80349B34 == speed || route->count_22E == 0) {
            frames = 0;
        } else {
            f32 ratio = depth / ((f32)route->count_22E * speed);

            if (ratio < lbl_80349B34) {
                ratio = -ratio;
            }
            frames = (s32)math_round_away_from_zero(ratio);
        }
    }
    return frames;
}

/* Route spawner task. State 0 allocates the entry table for the model's count
   (menu_allocate_pointer_array) and falls into state 1; state 1 waits for route state 1 and
   spawns every entry at once, spacing them along y by speed * interval;
   state 2 respawns one missing entry per interval (or resets the table on
   route state 2). States 4 and 0xFF release the table and the task. The bare
   "case 5" shares the default body: retail's compare tree keeps that label. */
void route_spawner_task(RouteSpawnerTaskTask *task)
{
    RouteSpawnerTaskRoute *route;
    RouteSpawnerTaskEntry *entry;
    f32 speed;
    f32 step;
    s32 remaining;
    s32 timer;

    if (task == 0) {
        return;
    }
    route = task->route_24;
    if (route == 0) {
        return;
    }
    switch (task->state_19) {
    case 0:
        route->next_22C = 0;
        route->count_22E = route_count(route);
        route->entries_25C = menu_allocate_pointer_array(route->count_22E);
        if (route->entries_25C == 0) {
            task->state_19 = 3;
            break;
        }
        task->state_19 = 1;
    case 1:
        if (actor_poll_sync_record(route) != 1) {
            break;
        }
        speed = route_speed(route);
        step = speed * (f32)spawn_interval(route);
        route->next_22C = 0;
        remaining = route->count_22E;
        while (remaining > 0) {
            if (route->next_22C >= route->count_22E) {
                route->next_22C %= route->count_22E;
            }
            entry = route_spawner_spawn_falling_child(task, route->next_22C, route->count_22E);
            if (entry == 0) {
                break;
            }
            entry->child_24->y_3C += step * (f32)remaining--;
            route->entries_25C[route->next_22C++] = entry;
        }
        route->timer_180 = 0;
        task->state_19 = 2;
        break;
    case 2:
        if (actor_poll_sync_record(route) != 2) {
            timer = route->timer_180;
            if (timer > 0) {
                timer--;
            }
            route->timer_180 = timer;
            if (timer > 0) {
                break;
            }
            if (route->next_22C >= route->count_22E) {
                route->next_22C %= route->count_22E;
            }
            if (route->entries_25C[route->next_22C] != 0) {
                break;
            }
            entry = route_spawner_spawn_falling_child(task, route->next_22C, route->count_22E);
            if (entry != 0) {
                route->entries_25C[route->next_22C++] = entry;
            }
            route->timer_180 = spawn_interval(route);
        } else {
            menu_release_route_tasks(route->entries_25C, route->count_22E);
            route->next_22C = 0;
            task->state_19 = 1;
        }
        break;
    case 4:
    case 0xFF:
        menu_release_route_tasks(route->entries_25C, route->count_22E);
        menu_free_optional_block(route->entries_25C);
        route->entries_25C = 0;
        route->count_22E = 0;
        route->next_22C = 0;
        route_task_release(task);
        break;
    case 5:
    default:
        break;
    }
}
