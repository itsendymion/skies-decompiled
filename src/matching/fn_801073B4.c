/* Route-task state update recovered from retail behavior. */
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Point {
    s16 x;
    s16 y;
} Point;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct RouteData {
    s32 kind_00;
    u8 pad_04[0x0C];
    s32 value_10;
    u32 flags_14;
    u8 pad_18[0x10];
    s32 mode_28;
    s32 point_x_2C;
    s32 point_y_30;
    void *step_34;
    u32 table_38;
} RouteData;

typedef struct RouteRecord {
    u8 pad_00[0x10];
    RouteData *data_10;
    u8 pad_14[0x0C];
    void *resource_20;
} RouteRecord;

typedef struct Route {
    u8 pad_000[0x38];
    Vec3 position_38;
    u8 pad_044[0xA8];
    void *handle_EC;
    u8 pad_0F0[0x10];
    void *resource_100;
    u8 pad_104[0x6A];
    s16 motion_state_16E;
    u8 pad_170[0x20];
    f32 value_190;
    u8 pad_194[0x18];
    void *allocation_1AC;
    void *animation_1B0;
    u8 pad_1B4[0x14];
    RouteRecord *record_1C8;
} Route;

typedef enum RouteTaskState {
    ROUTE_TASK_START = 0,
    ROUTE_TASK_ACTIVE = 1,
    ROUTE_TASK_CLEANUP = 2,
    ROUTE_TASK_FINISH = 3,
    ROUTE_TASK_FORCED_CLEANUP = 0xFF
} RouteTaskState;

typedef struct RouteTask {
    u8 pad_00[0x19];
    RouteTaskState state_19;
    u8 pad_1A[6];
    f32 value_20;
    Route *route_24;
} RouteTask;

__declspec(section ".sdata") extern u8 uv_manager[];
__declspec(section ".sdata2") extern const f32 lbl_80349B34;
__declspec(section ".sdata2") extern const double lbl_80349B58;
__declspec(section ".sdata2") extern const f32 lbl_80349BA4;
__declspec(section ".sdata2") extern const f32 lbl_80349BA8;
__declspec(section ".sdata2") extern const f32 lbl_80349BAC;
__declspec(section ".sdata2") extern const f32 lbl_80349BB0;

extern s32 route_controller_record20_active(Route *route);
extern s32 route_record100_active(Route *route);
extern s32 route_parameter_count_above(Route *route, s32 value);
extern s32 route_parameter_count_at_least(Route *route, s32 value);
extern void texture_cache_register_list(void *resource);
extern s32 route_object_start_texture_animation(Route *route, Point *point, s32 frame, void *step,
                       void *table, void *other);
extern void actor_script_state_create(RouteTask *task);
extern void ship_route_select_pointer(Route *route, s32 value);
extern void *actor_record_motion_entry(Route *route, s32 value);
extern f32 route_table_value_fraction_twin(Route *route, s32 value);
extern s32 script_actor_step(Route *route);
extern void fade_layer_object_shown(Route *route);
extern void render_matrix_transform_point(s32 value, Vec3 *position, Vec3 *result);
extern void render_set_depth_test(s32 a, s32 b, s32 enabled);
extern void route_update_detailed_draw_and_animate(Route *route);
extern void route_update_detailed_draw_and_advance(Route *route);
extern void actor_script_state_free(Route *route);
extern void texture_slot_free_allocation(void *animation);
extern s32 texture_slot_release(void *heap, void *allocation);
extern void texture_cache_release_list(void *resource, s32 value);
extern void route_task_release(RouteTask *task);
extern void route_object_draw_plain_wrapped(Route *route);

static inline void GetRoutePoint(Route *route, Point *point)
{
    RouteData *data;

    if (point != 0) {
        if (route_parameter_count_above(route, 0xA) != 0 &&
            route_parameter_count_above(route, 0xB) != 0) {
            data = route->record_1C8->data_10;
            point->x = (s16)data->point_x_2C;
            point->y = (s16)data->point_y_30;
        } else {
            point->x = 0;
            point->y = 0;
        }
    }
}

void route_following_task(RouteTask *task)
{
    Route *route;
    RouteData *data;
    Point point;
    s32 mode;
    void *resource;
    void *new_resource;
    s32 frame;
    void *step;
    void *table;
    s32 result;
    f32 height_base;
    f32 value;

    if (task == 0) {
        return;
    }
    route = task->route_24;
    if (route == 0) {
        return;
    }

    switch (task->state_19) {
    case 0:
        resource = route->resource_100;
        new_resource = 0;
        if (route != 0) {
            if (route_controller_record20_active(route) != 0) {
                new_resource = route->record_1C8->resource_20;
            } else {
                new_resource = route->resource_100;
            }
        }
        route->resource_100 = new_resource;
        if (route_record100_active(route) != 0) {
            texture_cache_register_list(route->resource_100);
        }

        result = 0;
        if (route != 0 && resource != 0) {
            GetRoutePoint(route, &point);

            frame = 0;
            if (route_parameter_count_at_least(route, 0xE) != 0) {
                frame = 0;
                if (route_parameter_count_above(route, 0xD) != 0) {
                    frame = route->record_1C8->data_10->kind_00 - 0xD;
                }
            }
            step = 0;
            if (route_parameter_count_at_least(route, 0xE) != 0) {
                step = 0;
                if (route_parameter_count_above(route, 0xC) != 0) {
                    step = route->record_1C8->data_10->step_34;
                }
            }
            table = 0;
            if (route_parameter_count_at_least(route, 0xE) != 0) {
                table = 0;
                if (route_parameter_count_above(route, 0xD) != 0) {
                    table = &route->record_1C8->data_10->table_38;
                }
            }
            result = route_object_start_texture_animation(route, &point, frame, step, table, resource);
        }
        task->state_19 = result == 1 ? 1 : 3;
        actor_script_state_create(task);
        if (task->state_19 == 3) {
            return;
        }

        step = 0;
        if (route_parameter_count_at_least(route, 0xE) != 0) {
            step = 0;
            if (route_parameter_count_above(route, 0xC) != 0) {
                step = route->record_1C8->data_10->step_34;
            }
        }
        if (step == 0) {
            ship_route_select_pointer(route, 3);
        } else {
            ship_route_select_pointer(route, 4);
        }
        route->handle_EC = actor_record_motion_entry(route, 1);
        value = lbl_80349B34;
        if (route_parameter_count_at_least(route, 0xE) != 0) {
            value = route_table_value_fraction_twin(route, 8);
        }
        route->value_190 = value;
        mode = 0;
        if (route_parameter_count_at_least(route, 0xE) != 0) {
            mode = 0;
            switch (route->record_1C8->data_10->mode_28) {
            case 0: break;
            case 1: mode = 2; break;
            case 2: mode = 3; break;
            case 3: mode = 4; break;
            case 4: mode = 1; break;
            }
        }
        route->motion_state_16E = (s16)mode;
        /* fall through */
    case 1:
        if (script_actor_step(route) == 0) {
            s32 parameter;

            fade_layer_object_shown(route);
            data = route->record_1C8->data_10;
            parameter = data->kind_00 > 3 ? data->value_10 : 0;
            if (parameter == 0) {
                Vec3 position;
                f32 height;

                render_matrix_transform_point(0, &route->position_38, &position);
                height = position.z;
                height_base = lbl_80349BA4;
                task->value_20 = height_base + height;
                if (task->value_20 > lbl_80349BA8) {
                    task->value_20 = lbl_80349BA8;
                }
            } else if (parameter >= 0x100) {
                height_base = lbl_80349BAC;
                task->value_20 = height_base - (f32)(parameter - 0x100);
            } else if (parameter > 0) {
                task->value_20 = lbl_80349BB0;
            }

            data = route->record_1C8->data_10;
            if (!((data->kind_00 > 4 ? data->flags_14 : 0) & 8)) {
                render_set_depth_test(1, 3, 0);
            }

            step = 0;
            if (route_parameter_count_at_least(route, 0xE) != 0) {
                step = 0;
                if (route_parameter_count_above(route, 0xC) != 0) {
                    step = route->record_1C8->data_10->step_34;
                }
            }
            if (step == 0) {
                route_update_detailed_draw_and_advance(route);
            } else {
                route_update_detailed_draw_and_animate(route);
            }
            data = route->record_1C8->data_10;
            if (!((data->kind_00 > 4 ? data->flags_14 : 0) & 8)) {
                render_set_depth_test(1, 3, 1);
            }
        }
        return;
    case 2:
    case 0xFF:
        actor_script_state_free(route);
        if (route != 0) {
            if (route->animation_1B0 != 0) {
                *(u32 *)((u8 *)route->animation_1B0 + 4) = 0;
                texture_slot_free_allocation(route->animation_1B0);
                route->animation_1B0 = 0;
            }
            if (route->allocation_1AC != 0) {
                texture_slot_release(uv_manager, route->allocation_1AC);
                route->allocation_1AC = 0;
            }
        }
        if (route_record100_active(route) != 0) {
            texture_cache_release_list(route->resource_100, 0);
        }
        route_task_release(task);
        return;
    case 3:
        route_object_draw_plain_wrapped(route);
        return;
    case 0xFE:
    default:
        return;
    }
}
