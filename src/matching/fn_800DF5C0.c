typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct RouteLoaderTaskControllerData {
    u8 pad_00[0x24];
    u32 value_24;
} RouteLoaderTaskControllerData;

typedef struct RouteLoaderTaskController {
    u8 pad_00[0x10];
    RouteLoaderTaskControllerData *data_10;
} RouteLoaderTaskController;

typedef struct RouteLoaderTaskRoute {
    u8 pad_00[0x168];
    short state_168;
    u8 pad_16A[0x1C8 - 0x16A];
    RouteLoaderTaskController *controller_1C8;
    u8 pad_1CC[0x1EC - 0x1CC];
    u8 value_1EC;
    u8 value_1ED;
    signed char value_1EE;
    u8 pad_1EF[0x23C - 0x1EF];
    void *value_23C;
    u8 pad_240[0x25C - 0x240];
    void *value_25C;
    void *value_260;
    void **value_264;
    void *value_268;
} RouteLoaderTaskRoute;

typedef struct RouteLoaderTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x24 - 0x1A];
    RouteLoaderTaskRoute *route_24;
} RouteLoaderTaskTask;

extern void route_loader_machine(RouteLoaderTaskTask *task);
extern void menu_release_route_task(void *value);
extern int route_parameter_count_at_least(RouteLoaderTaskRoute *route, int value);
extern void arena_free_list0(void *value);
extern void arena_free_list0_clone(void *value);
extern void route_file_drop_node(int value, void *state);
extern void collision_pool_release(u16 value);
extern void texture_cache_release_archive(void *value, int state);
extern void route_task_release(RouteLoaderTaskTask *task);

void route_loader_task(RouteLoaderTaskTask *task) {
    int count;
    void **cursor;
    RouteLoaderTaskRoute *route;
    void **list;
    int state;

    if (task == 0) {
        return;
    }
    route = task->route_24;
    if (route == 0) {
        return;
    }

    state = task->state_19;
    if (state == 2) {
        goto cleanup;
    }
    if (state < 2) {
        if (state == 0) {
            goto initialize;
        }
        if (state >= 0) {
            goto delegate;
        }
        goto done;
    } else {
        if (state == 0xFF) {
            goto cleanup;
        }
        if (state >= 0xFF) {
            return;
        }
        return;
    }

initialize:
    if (route != 0) {
        route->value_25C = 0;
        route->value_260 = 0;
        route->value_264 = 0;
        route->value_268 = 0;
        route->value_23C = 0;
        route->value_1EC = 0;
        route->value_1ED = 0;
        route->value_1EE = -1;
    }
    if (route != 0) {
        route->state_168 = 0;
    }
    task->state_19 = 1;
    goto done;

delegate:
    route_loader_machine(task);
    goto done;

cleanup:
    if (route != 0) {
        if (route != 0) {
            list = route->value_264;
            if (list != 0) {
                if (list != 0) {
                    cursor = list;
                    while (*cursor != 0) {
                        menu_release_route_task(*cursor);
                        cursor++;
                    }
                    arena_free_list0(list);
                }
                route->value_264 = 0;
            }
        }
        {
            count = 0;
            if (route_parameter_count_at_least(route, 9) != 0) {
                count = route->controller_1C8->data_10->value_24 + 1;
            }
            if (count > 0) {
                collision_pool_release((u16)count);
            }
        }
        if (route->value_260 != 0) {
            route_file_drop_node(-1, route->value_260);
            texture_cache_release_archive(route->value_260, 0);
            arena_free_list0_clone(route->value_260);
            route->value_260 = 0;
        }
    }
    route_task_release(task);

done:
    ;
}
