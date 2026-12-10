typedef signed int s32;
typedef signed short s16;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct Point {
    s16 x;
    s16 y;
} Point;

typedef struct RouteDescriptor {
    u32 field_00;
    u8 pad_04[0x1C];
    void *field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2C;
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3C;
    u32 field_40;
    u32 field_44;
    u32 field_48;
    u32 field_4C;
} RouteDescriptor;

typedef struct RouteController {
    u8 pad_00[0x10];
    RouteDescriptor *record_10;
    u8 pad_14[0x0C];
    void *field_20;
    u8 pad_24[0xA4];
    void *record_C8;
} RouteController;

typedef struct RouteObject {
    u8 pad_000[0xEC];
    void *handle_EC;
    u8 pad_0F0[0x10];
    void *resource_100;
    u8 pad_104[0x6A];
    u16 motion_state_16E;
    u8 pad_170[0x10];
    s32 counter_180;
    u8 pad_184[0x08];
    f32 value_18C;
    f32 value_190;
    u8 pad_194[0x04];
    s32 state_198;
    u8 pad_19C[0x10];
    void *allocation_1AC;
    void *animation_1B0;
    u8 pad_1B4[0x14];
    RouteController *controller_1C8;
    u8 pad_1CC[0x40];
    u32 value_20C;
    u32 value_210;
    u32 value_214;
} RouteObject;

typedef struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x06];
    f32 value_20;
    RouteObject *route_24;
} RouteTask;

typedef struct CallbackObject {
    u8 pad_00[0x24];
    RouteObject *route_24;
} CallbackObject;

__declspec(section ".sdata") extern char uv_manager[];
__declspec(section ".sdata2") extern const f32 lbl_80349B34;
__declspec(section ".sdata2") extern const double lbl_80349B58;
__declspec(section ".sdata2") extern const f32 lbl_80349B70;
__declspec(section ".sdata2") extern const f32 lbl_80349B90;

extern s32 route_controller_record20_active(RouteObject *route);
extern s32 route_record100_active(RouteObject *route);
extern s32 route_parameter_count_above(RouteObject *route, u32 threshold);
extern s32 route_parameter_count_at_least(RouteObject *route, u32 threshold);
extern s32 script_actor_step(RouteObject *route);
extern void ship_route_select_pointer(RouteObject *route, s32 id);
extern void *actor_record_motion_entry(RouteObject *route, s32 id);
extern f32 route_table_value_fraction_twin(RouteObject *route, s32 id);
extern void delayed_sound_task(void);
extern CallbackObject *route_actor_task_spawn(RouteTask *task, void (*callback)(void));
extern s32 route_object_start_texture_animation(RouteObject *route, Point *point, u32 frame,
                       s32 step, void *table, void *other);
extern void actor_script_state_create(RouteTask *task);
extern void actor_script_state_free(RouteObject *route);
extern void texture_slot_free_allocation(void *animation);
extern s32 texture_slot_release(void *heap, void *allocation);
extern void texture_cache_register_list(void *resource);
extern void texture_cache_release_list(void *resource, s32 value);
extern s32 game_rand(void);
extern void route_object_restart_frame_animation(RouteObject *route, s32 value);
extern void route_update_detailed_draw_and_animate(RouteObject *route);
extern void route_update_detailed_draw_and_advance(RouteObject *route);
extern void route_object_draw_plain_wrapped(RouteObject *route);
extern void route_task_release(RouteTask *task);
extern s32 __abs(s32 value);

void route_idle_wander_task_twin(RouteTask *task) {
    RouteObject *route;
    Point point;
    s32 table;
    s32 step;
    s32 parameter;
    s32 duration;
    void *resource;
    void *new_resource;
    s32 result;
    s32 mode;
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
    case 0xFF:
        goto state_5;
    case 6:
        goto state_6;
    case 0xFE:
    default:
        goto done;
    }

state_0:
    resource = route->resource_100;
    new_resource = 0;
    if (route != 0) {
        if (route_controller_record20_active(route) != 0) {
            new_resource = route->controller_1C8->field_20;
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
            if (route_parameter_count_above(route, 0x0F) != 0 &&
                route_parameter_count_above(route, 0x10) != 0) {
                RouteDescriptor *point_descriptor;

                point_descriptor = route->controller_1C8->record_10;
                point.x = point_descriptor->field_40;
                point.y = point_descriptor->field_44;
            } else {
                point.x = 0;
                point.y = 0;
            }
        }

        parameter = 0;
        if (route_parameter_count_at_least(route, 0x13) != 0) {
            parameter = 0;
            if (route_parameter_count_above(route, 0x12) != 0) {
                parameter = route->controller_1C8->record_10->field_00 - 0x12;
            }
        }
        step = 0;
        if (route_parameter_count_at_least(route, 0x13) != 0) {
            step = 0;
            if (route_parameter_count_above(route, 0x11) != 0) {
                step = route->controller_1C8->record_10->field_48;
            }
        }
        table = 0;
        if (route_parameter_count_at_least(route, 0x13) != 0) {
            table = 0;
            if (route_parameter_count_above(route, 0x12) != 0) {
                table = (s32)(route->controller_1C8->record_10) + 0x4C;
            }
        }
        result = route_object_start_texture_animation(route, &point, parameter, step, (void *)table,
                             resource);
    }
    task->state_19 = result == 1 ? 1 : 6;
    actor_script_state_create(task);
    if (task->state_19 == 6) {
        goto done;
    }
    goto state_1_prepare;

state_1:
    goto state_1_common;

state_1_prepare:
    ship_route_select_pointer(route, 4);
    route->handle_EC = actor_record_motion_entry(route, 1);
    saved = lbl_80349B34;
    if (route_parameter_count_at_least(route, 0x13) != 0) {
        saved = route_table_value_fraction_twin(route, 8);
    }
    route->value_190 = saved;
    mode = 0;
    if (route_parameter_count_at_least(route, 0x13) != 0) {
        mode = 0;
        switch (route->controller_1C8->record_10->field_28) {
        case 0:
            break;
        case 1:
            mode = 2;
            break;
        case 2:
            mode = 3;
            break;
        case 3:
            mode = 4;
            break;
        case 4:
            mode = 1;
            break;
        }
    }
    route->motion_state_16E = (s16)mode;

state_1_common:
    if (route != 0) {
        if (route != 0) {
            route->value_18C = lbl_80349B34;
            route->state_198 = 0;
            route_object_restart_frame_animation(route, 0);
        }
        saved = lbl_80349B34;
        if (route_parameter_count_at_least(route, 0x13) != 0) {
            saved = route_table_value_fraction_twin(route, 8);
        }
        route->value_190 = saved;
        parameter = 0;
        if (route_parameter_count_at_least(route, 0x13) != 0) {
            parameter = 0;
            if (route_parameter_count_above(route, 0x0A) != 0) {
                duration = route->controller_1C8->record_10->field_2C;
                parameter = duration < 0 ? 0 : duration;
            }
        }
        route->counter_180 = parameter;
    }
    task->state_19 = 2;
    goto state_2;

state_2:
    {
        s32 counter;

        if (script_actor_step(route) != 0) {
            goto done;
        }
        counter = route->counter_180;
        if (counter > 0) {
            counter--;
        }
        route->counter_180 = counter;
        if (counter > 0) {
            goto done;
        }
        if (lbl_80349B70 * (f32)game_rand() < lbl_80349B90) {
            task->state_19 = 3;
        } else {
            task->state_19 = 1;
        }
    }
    goto done;

state_3:
    {
        if (route_parameter_count_at_least(route, 0x13) != 0) {
            RouteDescriptor *descriptor;
            CallbackObject *callback;
            s32 state_frame;
            s32 state_step;
            s32 state_table;
            s32 state_other;

            descriptor = route->controller_1C8->record_10;
            state_frame = descriptor->field_30;
            state_step = descriptor->field_34;
            state_table = descriptor->field_38;
            state_other = descriptor->field_3C;
            callback = route_actor_task_spawn(task, delayed_sound_task);
            if (callback != 0) {
                callback->route_24->value_20C = state_frame;
                callback->route_24->value_210 = state_step;
                callback->route_24->value_214 = state_table;
                callback->route_24->counter_180 = state_other;
            }
        }
    }
    task->state_19 = 4;

state_4:
    if (script_actor_step(route) != 0) {
        goto done;
    }
    route_update_detailed_draw_and_animate(route);
    if (route->state_198 == 1) {
        task->state_19 = 1;
    }
    goto done;

state_5:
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
    goto done;

state_6:
    route_object_draw_plain_wrapped(route);
    goto done;

done:
    ;
}
