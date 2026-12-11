typedef signed int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct PlatformActorTaskTask PlatformActorTaskTask;
typedef struct PlatformActorTaskRoute PlatformActorTaskRoute;
typedef struct PlatformActorTaskController PlatformActorTaskController;
typedef struct PlatformActorTaskResource PlatformActorTaskResource;
typedef struct PlatformActorTaskList PlatformActorTaskList;

struct PlatformActorTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    PlatformActorTaskRoute *route_24;
};

struct PlatformActorTaskResource {
    u8 pad_00[0x06];
    u16 flags_06;
    u8 pad_08[0x14];
    void *route_1C;
    u8 pad_20[0x04];
    void *route_24;
    u8 pad_28[0x08];
    f32 x_30;
    f32 x_34;
    f32 x_38;
};

struct PlatformActorTaskList {
    s32 count_00;
    s32 id_04;
};

struct PlatformActorTaskController {
    u8 pad_00[0x04];
    s32 id_04;
    u8 pad_08[0x08];
    PlatformActorTaskList *list_10;
};

struct PlatformActorTaskRoute {
    u8 pad_00[0x38];
    f32 x_38;
    f32 x_3C;
    f32 x_40;
    u8 pad_44[0xA0];
    void *resource_1E4;
    u8 pad_E8[0xCC];
    PlatformActorTaskResource *resource_1B4;
    u8 pad_1B8[0x10];
    PlatformActorTaskController *controller_1C8;
    u8 pad_1CC[0x90];
    PlatformActorTaskResource *resource_25C;
};

extern PlatformActorTaskResource *collision_resource_find(u16 first, u16 second);
extern void pool_resource_set_matrices(PlatformActorTaskResource *resource);
extern void pool_resource_moved(PlatformActorTaskResource *resource);
extern void resource_carry_point_two(void *first, void *second,
                        PlatformActorTaskResource *transform);
extern void route_task_release_models(PlatformActorTaskTask *task);
extern void object_textures_register(PlatformActorTaskRoute *route);
extern s32 fade_layer_object_shown(PlatformActorTaskRoute *route);
extern void route_object_draw_with_textures(PlatformActorTaskRoute *route);

void platform_actor_task(PlatformActorTaskTask *task) {
    PlatformActorTaskRoute *route = task->route_24;
    PlatformActorTaskController *controller;
    PlatformActorTaskResource *resource;
    PlatformActorTaskResource *other;
    u8 next_state;

    switch (task->state_19) {
    case 0:
    case 0xFE:
        object_textures_register(route);
        controller = route->controller_1C8;
        if (controller == 0) {
            next_state = 1;
        } else {
            resource = collision_resource_find(0xFFFF, controller->id_04);
            route->resource_1B4 = resource;
            if (resource != 0) {
                resource->route_1C = &route->x_38;
                resource->route_24 = &route->pad_44;
                pool_resource_set_matrices(resource);
            }
            if (controller->list_10->count_00 > 0) {
                if (controller->list_10->id_04 >= 0) {
                    other = collision_resource_find(0xFFFF, controller->list_10->id_04);
                    route->resource_25C = other;
                } else {
                    route->resource_25C = 0;
                }
            }
            next_state = 1;
        }
        task->state_19 = next_state;
        break;
    case 1:
        {
            PlatformActorTaskResource *primary = route->resource_1B4;
            PlatformActorTaskResource *secondary;

            if (primary != 0) {
                pool_resource_moved(primary);
                secondary = route->resource_25C;
                if (secondary != 0) {
                    resource_carry_point_two(&route->x_38, &route->x_38, secondary);
                    if (route->x_38 != primary->x_30 ||
                        route->x_3C != primary->x_34 ||
                        route->x_40 != primary->x_38) {
                        primary->flags_06 |= 1;
                    }
                }
            }
        }
        if (route->resource_1E4 != 0 && fade_layer_object_shown(route) != 0) {
            route_object_draw_with_textures(route);
        }
        break;
    default:
        controller = route->controller_1C8;
        if (controller != 0) {
            resource = collision_resource_find(0xFFFF, controller->id_04);
            if (resource != 0) {
                if (resource->route_1C == &route->x_38) {
                    resource->route_1C = (u8 *)resource + 0x30;
                }
                if (resource->route_24 == &route->pad_44) {
                    resource->route_24 = (u8 *)resource + 0x48;
                }
            }
        }
        route_task_release_models(task);
    }
}
