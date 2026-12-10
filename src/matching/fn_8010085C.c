typedef unsigned char u8;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;
typedef struct RouteBackref RouteBackref;

struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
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
extern void route_object_draw_deferred_fog(RouteObject* route);
extern void collision_list_unlink(void* resource);

/* "mapDrawMod" handler (lbl_802E2888): runs route_object_draw_deferred_fog each frame in
   state 1 and releases the route task in state 0xFF. */
void map_draw_mod_handler(RouteTask* task) {
    RouteObject* route;
    RouteBackref* backref;

    route = task->route_24;
    switch (task->state_19) {
    case 0:
    case 0xFE:
        task->state_19 = 1;
        break;
    case 1:
        route_object_draw_deferred_fog(route);
        break;
    /* Same release sequence as route_task_release. */
    case 0xFF:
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
