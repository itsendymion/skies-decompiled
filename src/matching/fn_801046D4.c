typedef signed int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptedOffsetSpinnerPlainTaskTask ScriptedOffsetSpinnerPlainTaskTask;
typedef struct ScriptedOffsetSpinnerPlainTaskRoute ScriptedOffsetSpinnerPlainTaskRoute;
typedef struct ScriptedOffsetSpinnerPlainTaskController ScriptedOffsetSpinnerPlainTaskController;
typedef struct ScriptedOffsetSpinnerPlainTaskControllerRecord ScriptedOffsetSpinnerPlainTaskControllerRecord;
typedef struct ScriptedOffsetSpinnerPlainTaskControllerValues ScriptedOffsetSpinnerPlainTaskControllerValues;

struct ScriptedOffsetSpinnerPlainTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x06];
    f32 value_20;
    ScriptedOffsetSpinnerPlainTaskRoute *route_24;
};

struct ScriptedOffsetSpinnerPlainTaskControllerRecord {
    u8 pad_00[0x24];
    s32 value_24;
    s32 value_28;
};

struct ScriptedOffsetSpinnerPlainTaskControllerValues {
    s32 direction;
    s32 amount;
};

struct ScriptedOffsetSpinnerPlainTaskController {
    u8 pad_00[0x10];
    ScriptedOffsetSpinnerPlainTaskControllerRecord *record_10;
};

struct ScriptedOffsetSpinnerPlainTaskRoute {
    u8 pad_00[0x74];
    u16 field_74;
    u8 pad_76[0x3E];
    f32 field_B4;
    f32 field_B8;
    f32 field_BC;
    s32 values_C0[3];
    u8 pad_CC[0x34];
    void *resource_100;
    u8 pad_104[0x68];
    u16 field_16C;
    u8 pad_16E[0x08];
    u16 field_176;
    u8 pad_178[0x50];
    ScriptedOffsetSpinnerPlainTaskController *controller_1C8;
    u8 pad_1CC[0x44];
    s32 field_210;
    u8 pad_214[0x08];
    u8 state_21C;
    u8 pad_21D[0x0B];
};

extern const f32 lbl_80349B30;
extern const f32 lbl_80349B34;
extern const f32 lbl_80349B7C;

extern s32 route_record100_active(ScriptedOffsetSpinnerPlainTaskRoute *route);
extern void texture_cache_register_list(void *resource);
extern void object_param_block_set_defaults(s32 value, ScriptedOffsetSpinnerPlainTaskRoute *route);
extern s32 route_parameter_count_at_least(ScriptedOffsetSpinnerPlainTaskRoute *route, s32 id);
extern void actor_script_state_create(ScriptedOffsetSpinnerPlainTaskTask *task);
extern void ship_route_select_pointer(ScriptedOffsetSpinnerPlainTaskRoute *route, s32 id);
extern s32 script_actor_step(ScriptedOffsetSpinnerPlainTaskRoute *route);
extern s32 fade_layer_object_shown(ScriptedOffsetSpinnerPlainTaskRoute *route);
extern void route_object_draw_plain_wrapped(ScriptedOffsetSpinnerPlainTaskRoute *route);
extern void actor_script_state_free(ScriptedOffsetSpinnerPlainTaskRoute *route);
extern void texture_cache_release_list(void *resource, s32 value);
extern void route_task_release(ScriptedOffsetSpinnerPlainTaskTask *task);

void scripted_offset_spinner_plain_task(ScriptedOffsetSpinnerPlainTaskTask *task) {
    ScriptedOffsetSpinnerPlainTaskRoute *route;
    s32 state;
    ScriptedOffsetSpinnerPlainTaskControllerRecord *record;
    ScriptedOffsetSpinnerPlainTaskControllerValues values;
    s32 mapped;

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
            values.direction = record->value_24;
            values.amount = record->value_28;
        } else {
            values.direction = 0;
            values.amount = values.direction;
        }

        if (&route->state_21C != 0) {
            switch (values.direction) {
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
            route->state_21C = mapped;
        }

        if (&route->field_210 != 0) {
            switch (values.direction) {
            case 3:
            case 1:
            case 5:
                values.amount = -values.amount;
                break;
            case 0:
            case 2:
            case 4:
                break;
            default:
                values.amount = 0;
                break;
            }
            route->field_210 =
                (s32)(lbl_80349B30 * (f32)values.amount);
        }
    }

    route->field_16C = 1;
    route->field_B4 = lbl_80349B34;
    route->field_B8 = lbl_80349B34;
    route->field_BC = lbl_80349B34;
    route->values_C0[0] = 0;
    route->values_C0[1] = 0;
    route->values_C0[2] = 0;
    actor_script_state_create(task);
    ship_route_select_pointer(route, 0);
    task->state_19 = 1;
    task->value_20 = lbl_80349B7C;
    route->field_176 |= 0x4000;

update:
    if (script_actor_step(route) == 0) {
        route->values_C0[route->state_21C] += route->field_210;
        if (fade_layer_object_shown(route) != 0) {
            route_object_draw_plain_wrapped(route);
        }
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
