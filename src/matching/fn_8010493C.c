typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;
typedef struct RouteController RouteController;
typedef struct RouteRecord RouteRecord;
typedef struct RouteValues RouteValues;

struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x6];
    f32 field_20;
    RouteObject *route_24;
};

struct RouteRecord {
    u8 pad_00[0x24];
    s32 mode_24;
    s32 value_28;
};

struct RouteValues {
    s32 mode;
    s32 delta;
};

struct RouteController {
    u8 pad_00[0x10];
    RouteRecord *record_10;
};

struct RouteObject {
    u8 pad_00[0x20];
    f32 field_20;
    u8 pad_24[0x14];
    f32 field_38;
    f32 field_3C;
    f32 field_40;
    s32 field_44[3];
    u8 pad_50[0x24];
    u16 field_74;
    u8 pad_76[0x8A];
    void *resource_100;
    u8 pad_104[0xC4];
    RouteController *controller_1C8;
    u8 pad_1CC[0x44];
    s32 field_210;
    u8 pad_214[8];
    u8 mode_21C;
};

extern const f32 lbl_80349B30;
extern const f32 lbl_80349B7C;

extern s32 route_record100_active(RouteObject *route);
extern void texture_cache_register_list(void *resource);
extern void object_param_block_set_defaults(s32 arg0, RouteObject *route);
extern s32 route_parameter_count_at_least(RouteObject *route, u32 threshold);
extern void actor_script_state_create(RouteTask *task);
extern void ship_route_select_pointer(RouteObject *route, s32 arg1);
extern s32 script_actor_step(RouteObject *route);
extern s32 fade_layer_object_shown(RouteObject *route);
extern void route_object_draw_plain_wrapped(RouteObject *route);
extern void actor_script_state_free(RouteObject *route);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void route_task_release(RouteTask *task);

void scripted_spinner_task(RouteTask *task) {
    RouteObject *route;
    s32 state;
    RouteValues values;
    s32 mapped;
    RouteRecord *record;

    route = task->route_24;
    state = task->state_19;

    if (state == 3) {
        goto cleanup;
    }
    if (state < 3) {
        if (state == 1) {
            goto update;
        }
        if (state >= 1) {
            goto done;
        }
        if (state >= 0) {
            goto initialize;
        }
        goto done;
    } else {
        if (state == 0xFF) {
            goto cleanup;
        }
        if (state >= 0xFF) {
            return;
        }
        return;
    }

initialize:
    if (route_record100_active(route) != 0) {
        texture_cache_register_list(route->resource_100);
    }
    if (route != 0) {
        object_param_block_set_defaults(0, route);
        route->field_74 = 5;
        if (route_parameter_count_at_least(route, 0xA) != 0) {
            record = route->controller_1C8->record_10;
            values.mode = record->mode_24;
            values.delta = record->value_28;
        } else {
            values.mode = 0;
            values.delta = values.mode;
        }
        if (&route->mode_21C != 0) {
            switch (values.mode) {
            case 0:
            case 1:
                mapped = 0;
                break;
            case 2:
            case 3:
                mapped = 1;
                break;
            case 4:
            case 5:
                mapped = 2;
                break;
            default:
                mapped = 0;
                break;
            }
            route->mode_21C = mapped;
        }
        if (&route->field_210 != 0) {
            switch (values.mode) {
            case 3:
            case 1:
            case 5:
                values.delta = -values.delta;
                break;
            case 0:
            case 2:
            case 4:
                break;
            default:
                values.delta = 0;
                break;
            }
            route->field_210 = (s32)(lbl_80349B30 * values.delta);
        }
    }
    actor_script_state_create(task);
    ship_route_select_pointer(route, 0);
    task->field_20 = lbl_80349B7C;
    task->state_19 = 1;

update:
    if (script_actor_step(route) != 0) {
        goto done;
    }
    route->field_44[route->mode_21C] += route->field_210;
    if (fade_layer_object_shown(route) != 0) {
        route_object_draw_plain_wrapped(route);
    }
    goto done;

cleanup:
    actor_script_state_free(route);
    if (route_record100_active(route) != 0) {
        texture_cache_release_list(route->resource_100, 0);
    }
    route_task_release(task);

done:
    ;
}
