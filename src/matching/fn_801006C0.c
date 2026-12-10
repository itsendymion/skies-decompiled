struct RouteObject;
extern int fade_layer_object_shown(struct RouteObject *object);
extern void fade_layer_set_floats(float first, float second);
extern void fade_layer_set_colour(void *arg0);
extern void fade_layer_set_mode(int arg0);
extern void fade_layer_set_active(int arg0);

typedef signed char s8;
typedef unsigned char u8;

typedef struct RouteTask RouteTask;
typedef struct RouteCleanupTask RouteCleanupTask;
typedef struct RouteInitial RouteInitial;
typedef struct RouteObject RouteObject;
typedef struct RouteBackref RouteBackref;

struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    void* route_24;
};

struct RouteCleanupTask {
    u8 pad_00[0x24];
    RouteObject* route_24;
};

struct RouteInitial {
    u8 pad_00[0x100];
    void* field_100;
};

struct RouteBackref {
    u8 pad_00[0x38];
    RouteTask* task_38;
    u8 active_3C;
};

struct RouteObject {
    u8 pad_00[0x100];
    void* field_100;
    u8 pad_104[0xB8];
    void* resource_1BC;
    u8 pad_1C0[0x8];
    RouteBackref* backref_1C8;
};

extern void task_flag_finished_set(RouteTask* task);
extern void arena_free_list0(void* resource);
extern void route_object_draw_deferred_state(RouteObject* route);
extern void collision_list_unlink(void* resource);
extern void texture_cache_release_list(void* field, int arg1);
extern void texture_cache_register_list(void* field);

int route_object_shown(RouteObject *object) {
    return fade_layer_object_shown(object);
}

void route_object_fade_set_floats(float first, float second) {
    fade_layer_set_floats(first, second);
}

void route_object_fade_set_colour(void *arg0) {
    fade_layer_set_colour(arg0);
}

void route_object_fade_set_mode(s8 arg0) {
    fade_layer_set_mode(arg0);
}

void route_object_fade_set_active(s8 arg0) {
    fade_layer_set_active(arg0);
}

void plain_route_object_task(RouteTask* task) {
    RouteInitial* initial_route;
    RouteObject* route;
    RouteBackref* backref;

    initial_route = (RouteInitial*)task->route_24;
    switch (task->state_19) {
    case 0:
    case 0xFE:
        if (initial_route->field_100 != 0) {
            texture_cache_register_list(initial_route->field_100);
        }
        task->state_19 = 1;
        break;
    case 1:
        route_object_draw_deferred_state((RouteObject*)initial_route);
        break;
    case 0xFF:
        if (initial_route->field_100 != 0) {
            texture_cache_release_list(initial_route->field_100, 0);
        }

        route = ((RouteCleanupTask*)task)->route_24;
        if (route->resource_1BC != 0) {
            collision_list_unlink(route->resource_1BC);
            arena_free_list0(route->resource_1BC);
            route->resource_1BC = 0;
        }

        task_flag_finished_set(task);

        backref = route->backref_1C8;
        if (backref != 0 && backref->task_38 == task) {
            backref->task_38 = 0;
            route->backref_1C8->active_3C = 0;
        }
        break;
    }
}
