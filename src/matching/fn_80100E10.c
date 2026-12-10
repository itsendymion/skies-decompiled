typedef unsigned short u16;

typedef struct RouteTask RouteTask;
typedef struct RouteBackref RouteBackref;

extern RouteTask* spawned_task_init_object(RouteTask* task, u16 selector, RouteBackref* backref);
extern RouteTask* route_actor_task_spawn(void* allocator, void* kind);

/* Allocates a route task (route_actor_task_spawn) and initialises its route from
   the selector and back-reference (spawned_task_init_object). */
RouteTask* route_task_spawn_with_object(void* allocator, void* kind, u16 selector, RouteBackref* backref) {
    RouteTask* task;

    if ((task = route_actor_task_spawn(allocator, kind)) != 0) {
        spawned_task_init_object(task, selector, backref);
    }

    return task;
}
