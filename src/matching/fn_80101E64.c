typedef signed int s32;
typedef unsigned char u8;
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
    RouteObject* route_24;
};

struct RouteControllerRecord {
    u8 pad_00[0x28];
    s32 field_28;
    s32 field_2C;
};

struct RouteController {
    u8 pad_00[0x10];
    RouteControllerRecord* record_10;
};

struct RouteObject {
    u8 pad_00[0x38];
    f32 field_38;
    f32 field_3C;
    f32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    u8 pad_50[0x9C];
    s32 field_EC;
    u8 pad_F0[0x10];
    void* resource_100;
    u8 pad_104[0x7C];
    s32 field_180;
    u8 pad_184[0x8];
    f32 field_18C;
    f32 field_190;
    u8 pad_194[0x4];
    s32 field_198;
    u8 pad_19C[0x2C];
    RouteController* controller_1C8;
    u8 pad_1CC[0x40];
    s32 field_20C;
    s32 field_210;
};

extern f32 lbl_80349B30;
extern const f32 lbl_80349B34;

extern s32 route_record100_active(RouteObject* route);
extern void texture_cache_register_list(void* resource);
extern void actor_script_state_create(RouteTask* task);
extern void ship_route_select_pointer(RouteObject* route, s32 id);
extern s32 actor_record_motion_entry(RouteObject* route, s32 id);
extern s32 route_parameter_count_at_least(RouteObject* route, s32 threshold);
extern void actor_record_position(RouteObject* route, f32* value);
extern void actor_record_rotation_angles(RouteObject* route, void* value);
extern f32 route_table_value_fraction_twin(RouteObject* route, s32 id);
extern s32 script_actor_step(RouteObject* route);
extern void route_object_draw_with_textures(RouteObject* route);
extern f32 route_table_value_fraction(RouteObject* route, s32 id);
extern void actor_script_state_free(RouteObject* route);
extern void texture_cache_release_list(void* resource, s32 value);
extern void route_task_release(RouteTask* task);
extern void route_object_draw_plain_wrapped(RouteObject* route);

void motion_step_mover_task(RouteTask* task) {
    RouteObject* route;
    s32 state;
    s32 value;

    if (task == 0) {
        return;
    }
    route = task->route_24;
    if (route == 0) {
        return;
    }

    state = task->state_19;
    if (state == 5) {
        goto state_5;
    }
    if (state >= 5) {
        goto high_state;
    }

low_state:
    if (state == 2) {
        goto state_2;
    }
    if (state >= 2) {
        goto low_state_ge_2;
    }
    if (state == 0) {
        goto state_0;
    }
    if (state >= 0) {
        goto state_1;
    }
    goto done;

low_state_ge_2:
    if (state >= 4) {
        goto state_4;
    }
    goto state_3;

high_state:
    if (state == 0xFE) {
        goto done;
    }
    if (state >= 0xFE) {
        goto high_state_ge_fe;
    }
    if (state >= 7) {
        goto done;
    }
    goto state_6;

high_state_ge_fe:
    if (state >= 0x100) {
        goto done;
    }
    goto state_5;

state_0:
    if (route_record100_active(route) != 0) {
        texture_cache_register_list(route->resource_100);
    }
    actor_script_state_create(task);
    ship_route_select_pointer(route, 2);
    route->field_EC = actor_record_motion_entry(route, 1);
    value = 0;
    if (route_parameter_count_at_least(route, 0x11) != 0) {
        value = route->controller_1C8->record_10->field_2C;
    }
    route->field_210 = value;
    value = 0;
    if (route_parameter_count_at_least(route, 0x11) != 0) {
        value = route->controller_1C8->record_10->field_28;
    }
    route->field_20C = value;
    state = 1;
    if (route->field_20C <= 0) {
        state = 6;
    }
    task->state_19 = state;
    if (task->state_19 == 6) {
        goto done;
    }
state_1:
    {
        actor_record_position(route, &route->field_38);
        actor_record_rotation_angles(route, &route->field_44);
        {
            f32 step = lbl_80349B34;

            route->field_18C = step;
            if (route_parameter_count_at_least(route, 0x11) != 0) {
                step = route_table_value_fraction_twin(route, 8);
            }
            route->field_190 = step;
        }
        route->field_180 = route->field_20C;
        task->state_19 = 2;
    }
state_2:
    if (script_actor_step(route) != 0) {
        goto done;
    }
    route_object_draw_with_textures(route);
    if (route->field_198 != 1) {
        goto done;
    }
    route->field_198 = 0;
    if (route != 0) {
        route->field_38 += route_table_value_fraction(route, 0xB);
        route->field_3C += route_table_value_fraction(route, 0xC);
        route->field_40 += route_table_value_fraction(route, 0xD);
    }
    if (route != 0) {
        route->field_44 += (s32)(lbl_80349B30 * route_table_value_fraction(route, 0xE));
        route->field_48 += (s32)(lbl_80349B30 * route_table_value_fraction(route, 0xF));
        route->field_4C += (s32)(lbl_80349B30 * route_table_value_fraction(route, 0x10));
    }
    value = route->field_180;
    if (value > 0) {
        value--;
    }
    route->field_180 = value;
    if (route->field_180 > 0) {
        goto done;
    }
    if (route->field_210 <= 0) {
        task->state_19 = 1;
    } else {
        task->state_19 = 3;
    }
    goto done;
state_3:
    route->field_190 = lbl_80349B34;
    route->field_180 = route->field_210;
    task->state_19 = 4;
state_4:
    route_object_draw_with_textures(route);
    value = route->field_180;
    if (value > 0) {
        value--;
    }
    route->field_180 = value;
    if (value <= 0) {
        task->state_19 = 1;
    }
    goto done;
state_5:
    actor_script_state_free(route);
    if (route_record100_active(route) != 0) {
        texture_cache_release_list(route->resource_100, 0);
    }
    route_task_release(task);
    goto done;
state_6:
    route_object_draw_plain_wrapped(route);
done:
    ;
}
