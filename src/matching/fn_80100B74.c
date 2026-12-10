typedef unsigned char u8;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;
typedef struct RouteBackref RouteBackref;

struct RouteTask {
    u8 pad_00[0x24];
    RouteObject* route_24;
};

struct RouteBackref {
    u8 pad_00[0x38];
    RouteTask* task_38;
    u8 active_3C;
};

struct RouteObject {
    u8 pad_00[0x1BC];
    void* resource_1BC;
    u8 pad_1C0[0x8];
    RouteBackref* backref_1C8;
};

extern void task_flag_finished_set(RouteTask* task);
extern void arena_free_list0(void* resource);
extern void collision_list_unlink(void* resource);

/* Common route task release: frees the route resource at +0x1BC, flags the
   task for removal and clears the back-reference if it points here. */
void route_task_release(RouteTask* task) {
    RouteObject* route;
    RouteBackref* backref;

    route = task->route_24;
    if (route->resource_1BC != 0) {
        collision_list_unlink(route->resource_1BC);
        arena_free_list0(route->resource_1BC);
        route->resource_1BC = 0;
    }

    /* Sets task flag 0x40 (remove). */
    task_flag_finished_set(task);

    backref = route->backref_1C8;
    if (backref != 0 && backref->task_38 == task) {
        backref->task_38 = 0;
        route->backref_1C8->active_3C = 0;
    }
}
