typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;
typedef struct RouteController RouteController;
typedef struct RouteRecord RouteRecord;

struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    RouteObject *route_24;
};

struct RouteRecord {
    u8 pad_00[0x24];
    s32 field_24;
    u8 pad_28[0x0C];
    u32 field_34;
    u32 field_38;
};

struct RouteController {
    u8 pad_00[0x10];
    RouteRecord *record_10;
};

struct RouteObject {
    u8 pad_000[0x1C];
    f32 value_1C;
    u8 pad_020[0x158];
    u16 selector_178;
    u8 pad_17A[0x06];
    s32 timer_180;
    u8 pad_184[0x44];
    RouteController *controller_1C8;
    u8 pad_1CC[0x40];
    s32 index_20C;
    s32 count_210;
    u8 pad_214[0x08];
    u8 active_21C;
    u8 pad_21D[0x3F];
    RouteTask **tasks_25C;
};

extern const f32 lbl_80349B34;
extern const f32 lbl_80349B38;
extern const f32 lbl_80349B80;
extern const f32 lbl_80349B84;
extern const f32 lbl_80349B98;
extern const double lbl_80349B58;
extern const double lbl_80349B68;

extern s32 route_parameter_count_at_least(RouteObject *route, u32 threshold);
extern double fn_8026216C(double value);
extern void **menu_allocate_pointer_array(s32 count);
extern void gate_fade_state_step(RouteObject *route);
extern RouteTask *route_task_spawn_with_object(void *allocator, void *kind, u16 selector,
                               RouteController *backref);
extern void menu_release_route_tasks(RouteTask **tasks, s32 count);
extern void menu_free_optional_block(void *resource);
extern void route_task_release(RouteTask *task);
extern void rising_particle_task(void);

static inline s32 route_delay(RouteObject *route) {
    s32 delay;

    delay = 1;
    if (route_parameter_count_at_least(route, 0xE) != 0) {
        delay = 1;
        if (route->controller_1C8->record_10->field_24 >= 1) {
            delay = route->controller_1C8->record_10->field_24;
        }
    }
    return delay;
}

void rising_particle_spawner_task(RouteTask *task) {
    RouteObject *route;
    s32 delay;
    f32 value;
    f32 maximum;
    f32 minimum;
    f32 clamped;
    RouteTask *child;
    s32 index;
    u8 previous_active;

    if (task == 0) {
        return;
    }
    route = task->route_24;
    if (route == 0) {
        return;
    }

    switch (task->state_19) {
    case 0:
        delay = 0;
        if (route_parameter_count_at_least(route, 0xE) != 0) {
            delay = route_delay(route);

            maximum = lbl_80349B34;
            if (route_parameter_count_at_least(route, 0xE) != 0) {
                maximum = lbl_80349B80 + (f32)route->controller_1C8->record_10->field_34 / lbl_80349B38;
                clamped = maximum > lbl_80349B34 ? lbl_80349B34 : maximum;
                maximum = clamped < -1.0f ? -1.0f : clamped;
            }

            minimum = lbl_80349B80;
            if (route_parameter_count_at_least(route, 0xE) != 0) {
                minimum = -(f32)route->controller_1C8->record_10->field_38 / lbl_80349B38;
                minimum = minimum > lbl_80349B84 ? lbl_80349B84 : minimum;
            }

            value = (lbl_80349B80 - maximum) / minimum;
            value = (f32)fn_8026216C(value);
            delay = (s32)(f32)fn_8026216C((lbl_80349B98 + value) / (f32)delay);
        }
        route->count_210 = delay;
        route->tasks_25C = (RouteTask **)menu_allocate_pointer_array(route->count_210);
        route->index_20C = 0;
        route->value_1C = lbl_80349B34;
        if (route->count_210 <= 0) {
            task->state_19 = 2;
            return;
        }

        delay = route_delay(route);
        route->timer_180 = delay;
        task->state_19 = 1;
        /* fall through */
    case 1:
        gate_fade_state_step(route);
        index = route->timer_180;
        if (index > 0) {
            index--;
        }
        route->timer_180 = index;
        if (index > 0) {
            return;
        }

        if (route->index_20C >= route->count_210) {
            route->index_20C = 0;
        }
        if (route->tasks_25C != 0 &&
            route->tasks_25C[route->index_20C] == 0 &&
            route->count_210 > 0) {
            child = route_task_spawn_with_object(task, (void *)rising_particle_task,
                                route->selector_178, route->controller_1C8);
            if (child != 0 && child->route_24 != 0) {
                route->tasks_25C[route->index_20C] = child;
                previous_active = route->active_21C;
                route->active_21C = previous_active + 1;
                child->route_24->active_21C = previous_active;
                index = route->index_20C;
                route->index_20C = index + 1;
                child->route_24->index_20C = index;
            }
        }
        delay = route_delay(route);
        route->timer_180 = delay;
        return;

    case 3:
    case 0xFF:
        menu_release_route_tasks(route->tasks_25C, route->count_210);
        menu_free_optional_block(route->tasks_25C);
        route->tasks_25C = 0;
        route->index_20C = 0;
        route->count_210 = 0;
        route_task_release(task);
        break;
    case 4:
    default:
        break;
    }
}
