typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;
typedef struct RoutePath RoutePath;
typedef struct RouteResource RouteResource;
typedef struct RouteNameBlock RouteNameBlock;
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
    u8 pad_00[0x4];
    u32 count_04;
};

struct RouteResource {
    u8 pad_00[0x24];
    Vec3f* field_24;
    Vec3f* field_28;
};

struct RouteNameBlock {
    u8 pad_00[0x24];
    char name_24[1];
};

struct RouteObject {
    u8 pad_00[0xB4];
    Vec3f vec_B4;
    Vec3f vec_C0;
    u8 pad_CC[0x1C];
    RoutePath* path_E8;
    u8 pad_EC[0x80];
    u16 field_16C;
    u8 pad_16E[0x1E];
    f32 frame_18C;
    u8 pad_190[0x2C];
    RouteResource* resource_1BC;
    u8 pad_1C0[0x8];
    RouteNameBlock* name_block_1C8;
};

extern char path_follower_record_name[];
extern f32 lbl_80349AF8;
extern f32 lbl_80349AFC;
extern f64 lbl_80349B08;

extern void route_task_release_models(RouteTask *task);
extern void object_textures_register(RouteObject* route);
extern void route_object_draw_plain_wrapped(RouteObject* route);
extern void motion_drive_targets_from_path(RoutePath* path, Vec3f* current, f32 frame, Vec3f* next);
extern void collision_list_update_world(RouteResource* resource);
extern s32 fn_8025EF88(char* lhs, char* rhs);

void field_route_default_handler(RouteTask* task) {
    RouteObject* route;
    s32 state;
    f32 zero;

    route = task->route_24;
    state = task->state_19;
    switch (state) {
    case 3:
        goto update_resource;
    case 1:
        goto run_route;
    case 0:
        goto begin_route;
    case 0xFE:
        goto done_fe;
    case 0xFF:
        goto stop_route;
    }
    goto done;

done_fe:
    goto done;

begin_route:
    object_textures_register(route);
    if (fn_8025EF88(route->name_block_1C8->name_24, path_follower_record_name) == 0) {
        if (route->path_E8 != 0 && route->resource_1BC != 0) {
            zero = lbl_80349AF8;
            route->frame_18C = zero;
            route->resource_1BC->field_24 = &route->vec_B4;
            route->resource_1BC->field_28 = &route->vec_C0;
            route->vec_B4.z = zero;
            route->vec_B4.y = zero;
            route->vec_B4.x = zero;
            route->field_16C = 1;
            task->state_19 = 3;
            goto done;
        }

        task->state_19 = 2;
        goto done;
    }

    task->state_19 = 1;
    goto done;

update_resource:
    collision_list_update_world(route->resource_1BC);
    route->frame_18C = route->frame_18C + lbl_80349AFC;
    /* Keep the unsigned conversion in the retail single-precision family. */
    if (route->frame_18C > ((route->path_E8->count_04 - 1) * 1.0f)) {
        route->frame_18C = lbl_80349AF8;
    }
    motion_drive_targets_from_path(route->path_E8, &route->vec_B4, route->frame_18C, &route->vec_C0);
    goto done;

run_route:
    route_object_draw_plain_wrapped(route);
    goto done;

stop_route:
    route_task_release_models(task);

done:
    ;
}
