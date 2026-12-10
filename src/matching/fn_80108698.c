typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;
typedef struct RoutePath RoutePath;
typedef struct RouteList RouteList;
typedef struct RouteListOwner RouteListOwner;
typedef struct Vec3f Vec3f;

struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
};

struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    RouteObject* route_24;
};

struct RoutePath {
    u32 pad_00;
    u32 count_04;
};

struct RouteList {
    s32 count_00;
    u8 pad_04[0x20];
    s32 value_24;
};

struct RouteListOwner {
    u8 pad_00[0x10];
    RouteList* list_10;
};

struct RouteObject {
    u8 pad_00[0x4];
    s32 field_04;
    u8 pad_08[0xAC];
    Vec3f vec_B4;
    Vec3f vec_C0;
    u8 pad_CC[0x1C];
    RoutePath* path_E8;
    u8 pad_EC[0x80];
    u16 field_16C;
    u8 pad_16E[0x1E];
    f32 phase_18C;
    f32 value_190;
    u8 pad_194[0x34];
    RouteListOwner* list_owner_1C8;
};

extern f32 lbl_80349BD8;
extern void route_task_release_models(RouteTask* task);
extern s32 fade_layer_object_shown(RouteObject* route);
extern void route_object_draw_deferred_fog(RouteObject* route);
extern void motion_drive_targets_from_path(RoutePath* path, Vec3f* current, f32 frame, Vec3f* next);

void path_looping_object_task(RouteTask* task) {
    RouteObject* route;
    RouteList* list;
    s32 value;

    route = task->route_24;
    fade_layer_object_shown(route);

    switch (task->state_19) {
    case 0:
    case 0xFE:
        if (route->path_E8 != 0) {
            route->field_16C = 1;
            route->vec_B4.z = 0.0f;
            route->vec_B4.y = 0.0f;
            route->vec_B4.x = 0.0f;
            route->phase_18C = 0.0f;
            motion_drive_targets_from_path(route->path_E8, &route->vec_B4, 0.0f, &route->vec_C0);

            list = route->list_owner_1C8->list_10;
            if (list->count_00 > 8) {
                value = list->value_24;
            } else {
                value = 0;
            }
            if (value <= 0) {
                value = 100;
            }
            route->value_190 = lbl_80349BD8 * (f32)value;
            task->state_19 = 2;
        } else {
            task->state_19 = 1;
        }
        route->field_04 = 0;
        break;

    case 1:
        route_object_draw_deferred_fog(route);
        break;

    case 2:
        route_object_draw_deferred_fog(route);
        route->phase_18C = route->phase_18C + route->value_190;
        if (route->phase_18C > ((route->path_E8->count_04 - 1) * 1.0f)) {
            route->phase_18C = 0.0f;
        }
        motion_drive_targets_from_path(route->path_E8, &route->vec_B4, route->phase_18C, &route->vec_C0);
        break;

    default:
        route_task_release_models(task);
        break;
    }
}
