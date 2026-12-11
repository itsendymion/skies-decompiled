typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct RouteParameterGetController {
    u8 pad_00[0x10];
    s32 *record_10;
} RouteParameterGetController;

typedef struct RouteParameterGetRoute {
    u8 pad_00[0x74];
    u16 field_74;
    u8 pad_76[0x8A];
    void *resource_100;
    u8 pad_104[0xC4];
    RouteParameterGetController *controller_1C8;
} RouteParameterGetRoute;

typedef struct RouteParameterGetTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x06];
    f32 duration_20;
    RouteParameterGetRoute *route_24;
} RouteParameterGetTask;

extern const f32 lbl_80349B78;

extern s32 fade_layer_object_shown(RouteParameterGetRoute *route);
extern s32 route_record100_active(RouteParameterGetRoute *route);
extern void texture_cache_register_list(void *resource);
extern void object_param_block_set_defaults(s32 mode, RouteParameterGetRoute *route);
extern void route_object_draw_with_textures(RouteParameterGetRoute *route);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void route_task_release(RouteParameterGetTask *task);
extern void material_set_draw_parameters(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

/* Returns route parameter `index` from the controller record, or 0 when the record is shorter. */
static inline s32 route_parameter(RouteParameterGetRoute *route, s32 index)
{
    s32 *record = route->controller_1C8->record_10;

    return record[0] > index ? record[index + 1] : 0;
}

void route_parameter_get(RouteParameterGetTask *task)
{
    RouteParameterGetRoute *route;

    if (task == 0 || task->route_24 == 0) {
        return;
    }
    route = task->route_24;
    if (task->state_19 != 0xFE && task->state_19 != 0xFF && task->state_19 != 0 &&
        task->state_19 != 3 && !fade_layer_object_shown(route)) {
        return;
    }

    switch (task->state_19) {
    case 0: {
        s32 duration;

        if (route_record100_active(route)) {
            texture_cache_register_list(route->resource_100);
        }
        object_param_block_set_defaults(0, route);
        route->field_74 = 5;
        duration = route_parameter(route, 3);
        if (duration > 0) {
            task->duration_20 = lbl_80349B78 + (f32)duration;
        }
        task->state_19 = 1;
        break;
    }
    case 1:
        if (route_parameter(route, 4) & 4) {
            material_set_draw_parameters(6, 128, 0, 6, 128, 1);
            route_object_draw_with_textures(route);
            material_set_draw_parameters(4, 0, 0, 7, 0, 1);
        } else {
            route_object_draw_with_textures(route);
        }
        break;
    case 0xFE:
        break;
    case 3:
    case 0xFF:
        if (route_record100_active(route)) {
            texture_cache_release_list(route->resource_100, 0);
        }
        route_task_release(task);
        break;
    }
}
