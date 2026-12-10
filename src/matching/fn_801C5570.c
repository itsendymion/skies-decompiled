typedef unsigned char u8;
typedef signed int s32;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;
typedef struct RouteBackref RouteBackref;

struct RouteTask {
    u8 pad_00[0x24];
    RouteObject *route_24;
};

struct RouteBackref {
    u8 pad_00[0x38];
    RouteTask *task_38;
    u8 active_3C;
};

struct RouteObject {
    u8 pad_00[0x1BC];
    void *resource_1BC;
    u8 pad_1C0[0x8];
    RouteBackref *backref_1C8;
};

extern void arena_free_list0(void *resource);
extern void collision_list_unlink(void *resource);
extern int task_release(RouteTask *task);
extern void *task_is_linked(RouteTask *task);

/*
 * Applies the menu_release_route_task release to every non-null task of an array; the
 * array itself is neither cleared nor freed.
 */
void menu_release_route_tasks(RouteTask **tasks, s32 count) {
    RouteTask **cursor;
    RouteTask *task;
    RouteObject *route;
    s32 i;
    int has_backref;

    if (tasks != 0) {
        cursor = tasks;
        for (i = 0; i < count; i++) {
            task = *cursor;
            if (task != 0 && task_is_linked(task) != 0) {
                route = task->route_24;
                has_backref = 0;
                if (route != 0 && route->backref_1C8 != 0) {
                    has_backref = 1;
                }

                if (has_backref && task == route->backref_1C8->task_38) {
                    route->backref_1C8->task_38 = 0;
                    task->route_24->backref_1C8->active_3C = 0;
                }

                if (task_release(task) == 0) {
                    route = task->route_24;
                    if (route->resource_1BC != 0) {
                        collision_list_unlink(route->resource_1BC);
                        arena_free_list0(route->resource_1BC);
                        route->resource_1BC = 0;
                    }
                }
            }
            cursor++;
        }
    }
}
