typedef unsigned char u8;
typedef signed int s32;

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

extern void* player_actor;

extern void task_flag_finished_set(RouteTask* task);
extern void arena_free_list0(void* resource);
extern void collision_list_unlink(void* resource);

/* Default stage handler (stage_handler_find fallback): waits for the player, then
   idles; state 0xFF releases the task as route_task_release. */
void stage_default_handler(RouteTask* task) {
    RouteObject* route;
    RouteBackref* backref;
    s32 state;

    state = task->state_19;
    if (state == 0xFE) {
        goto maybe_start;
    }
    if (state >= 0xFE) {
        goto high_state;
    }
    if (state == 1) {
        return;
    }
    if (state >= 1) {
        return;
    }
    if (state >= 0) {
        goto maybe_start;
    }
    return;

high_state:
    /* Unreachable for the u8 state. */
    if (state >= 0x100) {
        goto done;
    }
    goto cleanup;

maybe_start:
    if (player_actor != 0) {
        task->state_19 = 1;
    }
    return;

cleanup:
    route = task->route_24;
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

done:
    ;
}
