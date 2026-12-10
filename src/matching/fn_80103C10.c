typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;
typedef struct RouteController RouteController;
typedef struct RouteControllerRecord RouteControllerRecord;
typedef struct RouteList RouteList;
typedef struct RouteCounter RouteCounter;
typedef struct RouteEntity RouteEntity;
typedef struct RouteEntityRecord RouteEntityRecord;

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
    s32 value_34;
    s32 value_38;
};

struct RouteList {
    u32 count_00;
    u8 pad_04[4];
    u32 value_08;
};

struct RouteController {
    u8 pad_00[4];
    u32 id_04;
    u8 pad_08[8];
    RouteControllerRecord *record_10;
    u8 pad_14[8];
    RouteList *list_1C;
};

struct RouteCounter {
    u8 pad_00[4];
    u32 count_04;
};

struct RouteEntityRecord {
    u8 pad_00[0x2A];
    u16 id_2A;
};

struct RouteEntity {
    u8 pad_00[0x38];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
    u8 pad_44[0x174];
    RouteEntityRecord *record_1B8;
};

struct RouteObject {
    u8 pad_00[0x5C];
    f32 delta_5C;
    f32 delta_60;
    f32 delta_64;
    u8 pad_68[0x0C];
    u16 field_74;
    u8 pad_76[0x72];
    RouteCounter *counter_E8;
    u32 field_EC;
    u8 pad_F0[0x10];
    void *resource_100;
    f32 target_104;
    f32 target_108;
    f32 target_10C;
    u8 pad_110[0x18];
    f32 origin_128;
    f32 origin_12C;
    f32 origin_130;
    u8 pad_134[0x58];
    f32 speed_18C;
    f32 field_190;
    u8 pad_194[0x14];
    f32 field_1A8;
    u8 pad_1AC[0x1C];
    RouteController *controller_1C8;
    u8 pad_1CC[0x80];
    f32 scale_24C;
};

extern RouteEntity *player_actor;
extern const f32 lbl_80349B34;
extern const f32 lbl_80349B3C;
extern const double lbl_80349B58;
extern const double lbl_80349B68;

extern void route_task_release(RouteTask *task);
extern s32 fade_layer_object_shown(RouteObject *route);
extern f32 vector_fraction_along(f32 *vector, f32 *delta);
extern void object_param_block_set_defaults(s32 arg0, RouteObject *route);
extern s32 controller_table_nonempty(RouteObject *route);
extern s32 route_record100_active(RouteObject *route);
extern s32 route_parameter_count_at_least(RouteObject *route, s32 id);
extern s32 route_has_controller(RouteObject *route);
extern void route_object_draw_with_textures(RouteObject *route);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void texture_cache_register_list(void *resource);

void player_scrubbed_motion_task(RouteTask *task)
{
    RouteObject *route;
    f32 *target;
    f32 *origin;
    f32 scale;
    f32 vector[3];
    f32 distance;
    s32 out_of_range;
    f32 speed;
    RouteEntity *entity;

    if (task == 0 || task->route_24 == 0) {
        return;
    }
    route = task->route_24;
    if (task->state_19 != 0xFE && task->state_19 != 0xFF && task->state_19 != 0 && task->state_19 != 3 &&
        fade_layer_object_shown(route) == 0) {
        return;
    }

    switch (task->state_19) {
    case 0:
        if (route_record100_active(route) != 0) {
            texture_cache_register_list(route->resource_100);
        }
        if (route != 0) {
            object_param_block_set_defaults(0, route);
            if (controller_table_nonempty(route) != 0 && route->controller_1C8->list_1C->count_00 >= 2) {
                route->field_EC = route->controller_1C8->list_1C->value_08;
            }
            scale = lbl_80349B34;
            route->field_190 = scale;
            route->field_1A8 = scale;
            if (route->counter_E8 != 0) {
                scale = (f32)route->counter_E8->count_04 - lbl_80349B3C;
            }
            route->scale_24C = scale;

            target = &route->target_104;
            if (target != 0) {
                *target = lbl_80349B34;
                route->target_108 = lbl_80349B34;
                route->target_10C = lbl_80349B34;
            }
            if (target != 0) {
                if (route_parameter_count_at_least(route, 0xE) != 0) {
                    *target = (f32)route->controller_1C8->record_10->value_24;
                    route->target_108 = (f32)route->controller_1C8->record_10->value_28;
                    route->target_10C = (f32)route->controller_1C8->record_10->value_2C;
                }
            }
            origin = &route->origin_128;
            if (origin != 0) {
                *origin = lbl_80349B34;
                route->origin_12C = lbl_80349B34;
                route->origin_130 = lbl_80349B34;
            }
            if (origin != 0) {
                if (route_parameter_count_at_least(route, 0xE) != 0) {
                    *origin = (f32)route->controller_1C8->record_10->value_30;
                    route->origin_12C = (f32)route->controller_1C8->record_10->value_34;
                    route->origin_130 = (f32)route->controller_1C8->record_10->value_38;
                }
            }
            route->delta_5C = *origin - *target;
            route->delta_60 = route->origin_12C - route->target_108;
            route->delta_64 = route->origin_130 - route->target_10C;
            route->field_74 = 5;
        }
        task->state_19 = 1;
        break;

    case 1:
        entity = player_actor;
        if (entity == 0 || entity->record_1B8 == 0 || route_has_controller(route) == 0 ||
            route->controller_1C8->id_04 != player_actor->record_1B8->id_2A) {
            route->speed_18C = lbl_80349B34;
        } else {
            entity = player_actor;
            vector[0] = entity->x_38 - route->target_104;
            vector[1] = entity->y_3C - route->target_108;
            vector[2] = entity->z_40 - route->target_10C;
            distance = vector_fraction_along(vector, &route->delta_5C);
            out_of_range = 0;
            if (distance <= lbl_80349B34 || distance > lbl_80349B3C) {
                out_of_range = 1;
            }
            if (out_of_range) {
                speed = 0.0f;
            } else {
                speed = distance * route->scale_24C;
            }
            route->speed_18C = speed;
        }
        route_object_draw_with_textures(route);
        break;

    case 0xFE:
        break;

    case 3:
    case 0xFF:
        if (route_record100_active(route) != 0) {
            texture_cache_release_list(route->resource_100, 0);
        }
        route_task_release(task);
        break;
    }
}
