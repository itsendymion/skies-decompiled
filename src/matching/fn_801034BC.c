typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteFallingChildTaskRoute RouteFallingChildTaskRoute;
typedef struct RouteFallingChildTaskOwnerRoute RouteFallingChildTaskOwnerRoute;
typedef struct RouteFallingChildTaskOwner RouteFallingChildTaskOwner;
typedef struct RouteFallingChildTaskTask RouteFallingChildTaskTask;

struct RouteFallingChildTaskRoute {
    u8 pad_00[0x38];
    f32 value_38;
    f32 value_3C;
    f32 value_40;
    u8 pad_44[0x18];
    f32 delta_5C;
    f32 delta_60;
    f32 delta_64;
    u8 pad_68[0x98];
    void *resource_100;
    u8 pad_104[0x128];
    u16 slot_22C;
    u8 pad_22E[0x1E];
    f32 limit_24C;
};

struct RouteFallingChildTaskOwnerRoute {
    u8 pad_00[0x25C];
    u32 *slots_25C;
};

struct RouteFallingChildTaskOwner {
    u8 pad_00[0x24];
    RouteFallingChildTaskOwnerRoute *route_24;
};

struct RouteFallingChildTaskTask {
    u8 pad_00[0x8];
    RouteFallingChildTaskOwner *owner_08;
    u8 pad_0C[0xD];
    u8 state_19;
    u8 pad_1A[0xA];
    RouteFallingChildTaskRoute *route_24;
};

extern s32 route_record100_active(RouteFallingChildTaskRoute *route);
extern void texture_cache_register_list(void *resource);
extern void route_object_draw_plain_wrapped(RouteFallingChildTaskRoute *route);
extern void texture_cache_release_list(void *resource, s32 value);
extern void route_task_release(RouteFallingChildTaskTask *task);

void route_falling_child_task(RouteFallingChildTaskTask *task) {
    RouteFallingChildTaskRoute *route;
    RouteFallingChildTaskOwnerRoute *owner_route;
    u32 *slots;
    s32 state;

    if (task == 0) {
        return;
    }

    route = task->route_24;
    if (route == 0) {
        return;
    }

    state = task->state_19;
    if (state == 4) {
        goto state_4;
    }
    if (state < 4) {
        if (state == 1) {
            goto done;
        }
        if (state >= 1) {
            goto state_2_dispatch;
        }
        if (state >= 0) {
            goto state_0;
        }
        goto done;

state_2_dispatch:
        if (state >= 3) {
            goto done;
        }
        goto state_2;
    } else {
        if (state == 0xFF) {
            goto state_4;
        }
        if (state >= 0xFF) {
            return;
        }
        return;
    }

state_0:
    if (route_record100_active(route) != 0) {
        texture_cache_register_list(route->resource_100);
    }
    task->state_19 = 2;
    goto done;

state_2:
    if (route != 0) {
        route->value_38 += route->delta_5C;
        route->value_3C += route->delta_60;
        route->value_40 += route->delta_64;
        route_object_draw_plain_wrapped(route);
    }
    if (route->value_3C <= route->limit_24C) {
        task->state_19 = 4;
    }
    goto done;

state_4:
    if (route_record100_active(route) != 0) {
        texture_cache_release_list(route->resource_100, 0);
    }

    if (task->owner_08 != 0) {
        owner_route = task->owner_08->route_24;
        if (owner_route != 0) {
            slots = owner_route->slots_25C;
            if (slots != 0) {
                slots[route->slot_22C] = 0;
            }
        }
    }

    route_task_release(task);

done:
    ;
}
