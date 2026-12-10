typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;
typedef struct RouteController RouteController;
typedef struct RouteControllerRecord RouteControllerRecord;

struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    RouteObject *route_24;
};

struct RouteControllerRecord {
    u8 pad_00[0x24];
    s32 value_24;
    s32 value_28;
    s32 value_2C;
    s32 value_30;
    u32 value_34;
};

struct RouteController {
    u8 pad_00[0x10];
    RouteControllerRecord *record_10;
};

struct RouteObject {
    u8 pad_00[0x38];
    f32 position_38;
    f32 position_3C;
    f32 position_40;
    u8 pad_44[0x18];
    f32 delta_5C;
    f32 delta_60;
    f32 delta_64;
    u8 pad_68[0x0C];
    u16 field_74;
    u8 pad_76[0x8A];
    void *resource_100;
    f32 target_104;
    f32 target_108;
    f32 target_10C;
    u8 pad_110[0x1C];
    f32 bound_12C;
    u8 pad_130[0x98];
    RouteController *controller_1C8;
};

extern const f32 lbl_80349B34;
extern const f32 lbl_80349B38;

extern void route_task_release(RouteTask *task);
extern s32 fade_layer_object_shown(RouteObject *route);
extern void object_param_block_set_defaults(s32 arg0, RouteObject *route);
extern s32 route_record100_active(RouteObject *route);
extern s32 route_parameter_count_at_least(RouteObject *route, s32 id);
extern void route_object_draw_plain_wrapped(RouteObject *route);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void texture_cache_register_list(void *resource);

void vertical_loop_mover_task(RouteTask *task) {
    RouteTask *self;
    RouteObject *route;

    self = task;
    route = self->route_24;
    switch (self->state_19) {
    case 0:
        if (route_record100_active(route) != 0) {
            texture_cache_register_list(route->resource_100);
        }
        object_param_block_set_defaults(0, route);
        route->field_74 = 5;
        route->delta_5C = lbl_80349B34;
        route->delta_60 = lbl_80349B34;
        route->delta_64 = lbl_80349B34;
        if (route_parameter_count_at_least(route, 0xD) != 0) {
            f32 offset;
            s32 offset_raw;
            u32 distance_raw;
            f32 speed;

            route->target_104 = (f32)route->controller_1C8->record_10->value_24;
            route->target_108 = (f32)route->controller_1C8->record_10->value_28;
            route->target_10C = (f32)route->controller_1C8->record_10->value_2C;
            distance_raw = route->controller_1C8->record_10->value_34;
            offset_raw = route->controller_1C8->record_10->value_30;
            speed = (f32)distance_raw / lbl_80349B38;
            offset = (f32)offset_raw;
            route->bound_12C = route->target_108 + offset;
            if (offset < 0.0f) {
                speed = -speed;
            }
            route->delta_60 = speed;
        } else {
            route->target_104 = route->position_38;
            route->target_108 = route->position_3C;
            route->target_10C = route->position_40;
            route->bound_12C = route->position_3C;
            route->delta_60 = lbl_80349B34;
        }
        self->state_19 = 1;
        break;

    case 1:
        route->position_38 += route->delta_5C;
        route->position_3C += route->delta_60;
        route->position_40 += route->delta_64;
        if ((route->delta_60 < 0.0f && route->position_3C < route->bound_12C) ||
            (route->delta_60 > 0.0f && route->position_3C > route->bound_12C)) {
            route->position_38 = route->target_104;
            route->position_3C = route->target_108;
            route->position_40 = route->target_10C;
        }
        if (fade_layer_object_shown(route) != 0) {
            route_object_draw_plain_wrapped(route);
        }
        break;

    case 0xFE:
        break;

    case 2:
    case 0xFF:
        if (route_record100_active(route) != 0) {
            texture_cache_release_list(route->resource_100, 0);
        }
        route_task_release(self);
        break;
    }
}
