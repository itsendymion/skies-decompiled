typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

__declspec(section ".sdata2") extern const f32 lbl_80349B34;
__declspec(section ".sdata2") extern const f32 lbl_80349B70;
__declspec(section ".sdata2") extern const f32 lbl_80349B90;

typedef struct RouteIdleWanderTaskShortTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    void *route_24;
} RouteIdleWanderTaskShortTask;

typedef struct RouteIdleWanderTaskShortRouteData RouteIdleWanderTaskShortRouteData;
typedef struct RouteIdleWanderTaskShortRouteRecord RouteIdleWanderTaskShortRouteRecord;

typedef struct RouteIdleWanderTaskShortRoute {
    u8 pad_000[0xEC];
    void *handle_EC;
    u8 pad_0F0[0x10];
    void *resource_100;
    u8 pad_104[0x6A];
    s16 mode_16E;
    u8 pad_170[0x10];
    s32 timer_180;
    u8 pad_184[8];
    f32 value_18C;
    f32 value_190;
    u8 pad_194[4];
    s32 state_198;
    u8 pad_19C[0x10];
    void *allocation_1AC;
    void *animation_1B0;
    u8 pad_1B4[0x14];
    RouteIdleWanderTaskShortRouteRecord *record_1C8;
} RouteIdleWanderTaskShortRoute;

struct RouteIdleWanderTaskShortRouteData {
    s32 value_00;
    u8 pad_04[0x28 - 0x04];
    s32 mode_28;
    s32 value_2C;
    s32 point_x_30;
    s32 point_y_34;
    s32 value_38;
    s32 value_3C;
};

struct RouteIdleWanderTaskShortRouteRecord {
    u8 pad_00[0x10];
    RouteIdleWanderTaskShortRouteData *data_10;
    u8 pad_14[0x0C];
    void *value_20;
};

typedef struct RouteIdleWanderTaskShortPoint {
    s16 x;
    s16 y;
} RouteIdleWanderTaskShortPoint;

extern s32 route_controller_record20_active(RouteIdleWanderTaskShortRoute *route);
extern s32 route_record100_active(RouteIdleWanderTaskShortRoute *route);
extern s32 route_parameter_count_above(RouteIdleWanderTaskShortRoute *route, s32 value);
extern s32 route_parameter_count_at_least(RouteIdleWanderTaskShortRoute *route, s32 value);
extern void texture_cache_register_list(void *resource);
extern s32 route_object_start_texture_animation(RouteIdleWanderTaskShortRoute *route, RouteIdleWanderTaskShortPoint *point,
                       s32 frame, s32 step, void *table, void *other);
extern void actor_script_state_create(RouteIdleWanderTaskShortTask *task);
extern void ship_route_select_pointer(RouteIdleWanderTaskShortRoute *route, s32 value);
extern void *actor_record_motion_entry(RouteIdleWanderTaskShortRoute *route, s32 value);
extern f32 route_table_value_fraction_twin(RouteIdleWanderTaskShortRoute *route, s32 value);
extern void route_object_restart_frame_animation(RouteIdleWanderTaskShortRoute *route, s32 value);
extern s32 script_actor_step(RouteIdleWanderTaskShortRoute *route);
extern s32 game_rand(void);
extern void route_update_detailed_draw_and_animate(RouteIdleWanderTaskShortRoute *route);
extern void actor_script_state_free(RouteIdleWanderTaskShortRoute *route);
extern void texture_slot_free_allocation(void *allocation);
extern void texture_slot_release(void *heap, void *allocation);
extern void route_task_release(RouteIdleWanderTaskShortTask *task);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void route_object_draw_plain_wrapped(RouteIdleWanderTaskShortRoute *route);
extern void *uv_manager;

void route_idle_wander_task_short(RouteIdleWanderTaskShortTask *task) {
    RouteIdleWanderTaskShortRoute *route;
    RouteIdleWanderTaskShortPoint point;
    s32 parameter;
    s32 step;
    s32 table;
    s32 random;
    s32 duration;
    void *resource;
    void *new_resource;
    s32 result;
    f32 saved;

    if (task == 0) {
        return;
    }
    route = task->route_24;
    if (route == 0) {
        return;
    }

    switch (task->state_19) {
    case 0:
        goto state_0;
    case 1:
        goto state_1;
    case 2:
        goto state_2;
    case 3:
        goto state_3;
    case 4:
        goto state_4;
    case 5:
        goto state_other;
    case 0xFF:
        goto state_4;
    case 0xFE:
    default:
        goto done;
    }

state_0:
        resource = route->resource_100;
        new_resource = 0;
        if (route != 0) {
            if (route_controller_record20_active(route) != 0) {
                new_resource = route->record_1C8->value_20;
            } else {
                new_resource = route->resource_100;
            }
        }
        route->resource_100 = new_resource;
        if (route_record100_active(route) != 0) {
            texture_cache_register_list(route->resource_100);
        }

        result = 0;
        if (route != 0) {
            if (&point != 0) {
                if (route_parameter_count_above(route, 0xB) != 0 &&
                route_parameter_count_above(route, 0xC) != 0) {
                    RouteIdleWanderTaskShortRouteData *point_data;

                    point_data = route->record_1C8->data_10;
                    point.x = point_data->point_x_30;
                    point.y = point_data->point_y_34;
                } else {
                    point.x = 0;
                    point.y = 0;
                }
            }
            parameter = 0;
            if (route_parameter_count_at_least(route, 0xF) != 0) {
                parameter = 0;
                if (route_parameter_count_above(route, 0xE) != 0) {
                    parameter = route->record_1C8->data_10->value_00 - 0xE;
                }
            }
            step = 0;
            if (route_parameter_count_at_least(route, 0xF) != 0) {
                step = 0;
                if (route_parameter_count_above(route, 0xD) != 0) {
                    step = route->record_1C8->data_10->value_38;
                }
            }
            table = 0;
            if (route_parameter_count_at_least(route, 0xF) != 0) {
                table = 0;
                if (route_parameter_count_above(route, 0xE) != 0) {
                    table = (s32)route->record_1C8->data_10 + 0x3C;
                }
            }
            result = route_object_start_texture_animation(route, &point, parameter, step,
                                 (void *)table, resource);
        }
        task->state_19 = (result == 1) ? 1 : 5;
        actor_script_state_create(task);
        if (task->state_19 == 5) {
            goto done;
        }
        goto state_1_prepare;

state_1:
        goto state_1_common;

state_1_prepare:
        ship_route_select_pointer(route, 4);
        route->handle_EC = actor_record_motion_entry(route, 1);
        saved = lbl_80349B34;
        if (route_parameter_count_at_least(route, 0xF) != 0) {
            saved = route_table_value_fraction_twin(route, 8);
        }
        route->value_190 = saved;
        parameter = 0;
        if (route_parameter_count_at_least(route, 0xF) != 0) {
            parameter = 0;
            switch (route->record_1C8->data_10->mode_28) {
            case 0:
                break;
            case 1:
                parameter = 2;
                break;
            case 2:
                parameter = 3;
                break;
            case 3:
                parameter = 4;
                break;
            case 4:
                parameter = 1;
                break;
            }
        }
        route->mode_16E = (s16)parameter;

state_1_common:
        if (route != 0) {
            if (route != 0) {
                route->value_18C = lbl_80349B34;
                route->state_198 = 0;
                route_object_restart_frame_animation(route, 0);
            }
            saved = lbl_80349B34;
            if (route_parameter_count_at_least(route, 0xF) != 0) {
                saved = route_table_value_fraction_twin(route, 8);
            }
            route->value_190 = saved;
            random = 0;
            if (route_parameter_count_at_least(route, 0xF) != 0) {
                random = 0;
                if (route_parameter_count_above(route, 0xA) != 0) {
                    duration = route->record_1C8->data_10->value_2C;
                    random = duration < 0 ? 0 : duration;
                }
            }
            route->timer_180 = random;
        }
        task->state_19 = 2;
state_2:
        if (script_actor_step(route) == 0) {
            random = route->timer_180;
            if (random > 0) {
                random -= 1;
            }
            route->timer_180 = random;
            if (random <= 0) {
                saved = lbl_80349B70 * (f32)game_rand();
                if (saved < lbl_80349B90) {
                    task->state_19 = 3;
                } else {
                    task->state_19 = 1;
                }
            }
        }
        goto done;
state_3:
        if (script_actor_step(route) == 0) {
            route_update_detailed_draw_and_animate(route);
            if (route->state_198 == 1) {
                task->state_19 = 1;
            }
        }
        goto done;
state_4:
        actor_script_state_free(route);
        if (route != 0) {
            if (route->animation_1B0 != 0) {
                *(u32 *)((u8 *)route->animation_1B0 + 4) = 0;
                texture_slot_free_allocation(route->animation_1B0);
                route->animation_1B0 = 0;
            }
            if (route->allocation_1AC != 0) {
                texture_slot_release(&uv_manager, route->allocation_1AC);
                route->allocation_1AC = 0;
            }
        }
        if (route_record100_active(route) != 0) {
            texture_cache_release_list(route->resource_100, 0);
        }
        route_task_release(task);
        goto done;
state_other:
    route_object_draw_plain_wrapped(route);
done:
    ;
}
