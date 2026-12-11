typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteIdleWanderTaskTask RouteIdleWanderTaskTask;
typedef struct RouteIdleWanderTaskRecord RouteIdleWanderTaskRecord;
typedef struct RouteIdleWanderTaskResource RouteIdleWanderTaskResource;
typedef struct RouteIdleWanderTaskData RouteIdleWanderTaskData;
typedef struct RouteIdleWanderTaskContainer RouteIdleWanderTaskContainer;
typedef struct RouteIdleWanderTaskAnimation RouteIdleWanderTaskAnimation;

typedef struct RouteIdleWanderTaskPoint {
    s16 x;
    s16 y;
} RouteIdleWanderTaskPoint;

struct RouteIdleWanderTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    RouteIdleWanderTaskRecord *record_24;
};

struct RouteIdleWanderTaskData {
    s32 frame_00;
    u8 pad_04[0x24];
    s32 kind_28;
    s32 duration_2C;
    s32 point_x_30;
    s32 point_y_34;
    s32 step_38;
    s32 table_3C;
};

struct RouteIdleWanderTaskContainer {
    u8 pad_00[0x10];
    RouteIdleWanderTaskData *data_10;
    u8 pad_14[0x0C];
    void *resource_20;
};

struct RouteIdleWanderTaskResource {
    u8 pad_00[0x08];
    void *field_08;
};

struct RouteIdleWanderTaskAnimation {
    u8 pad_00[0x04];
    s32 value_04;
    s32 state_08;
};

struct RouteIdleWanderTaskRecord {
    u8 pad_000[0xEC];
    void *handle_EC;
    u8 pad_0F0[0x10];
    RouteIdleWanderTaskResource *resource_100;
    u8 pad_104[0x6A];
    s16 half_16E;
    u8 pad_170[0x10];
    s32 timer_180;
    u8 pad_184[0x08];
    f32 value_18C;
    f32 value_190;
    u8 pad_194[0x04];
    s32 value_198;
    u8 pad_19C[0x10];
    void *resource_1AC;
    RouteIdleWanderTaskAnimation *animation_1B0;
    u8 pad_1B4[0x14];
    RouteIdleWanderTaskContainer *container_1C8;
};

extern const f32 lbl_80349B34;
extern const f32 lbl_80349B70;
extern const f32 lbl_80349B90;
__declspec(section ".sdata") extern const char uv_manager[];

extern s32 route_controller_record20_active(RouteIdleWanderTaskRecord *record);
extern s32 route_record100_active(RouteIdleWanderTaskRecord *record);
extern s32 route_parameter_count_above(RouteIdleWanderTaskRecord *record, s32 index);
extern s32 route_parameter_count_at_least(RouteIdleWanderTaskRecord *record, s32 index);
extern void *actor_record_motion_entry(RouteIdleWanderTaskRecord *record, s32 index);
extern f32 route_table_value_fraction_twin(RouteIdleWanderTaskRecord *record, s32 index);
extern void actor_script_state_create(RouteIdleWanderTaskTask *task);
extern void ship_route_select_pointer(RouteIdleWanderTaskRecord *record, s32 index);
extern s32 script_actor_step(RouteIdleWanderTaskRecord *record);
extern void route_object_restart_frame_animation(RouteIdleWanderTaskRecord *record, s16 index);
extern void route_update_detailed_draw_and_animate(RouteIdleWanderTaskRecord *record);
extern void actor_script_state_free(RouteIdleWanderTaskRecord *record);
extern void texture_slot_free_allocation(void *animation);
extern void texture_slot_release(const char *pool, void *resource);
extern void texture_cache_register_list(void *resource);
extern void texture_cache_release_list(void *resource, s32 mode);
extern s32 game_rand(void);
extern void route_task_release(RouteIdleWanderTaskTask *task);
extern s32 route_object_start_texture_animation(RouteIdleWanderTaskRecord *record, RouteIdleWanderTaskPoint *point,
                       s32 frame, s32 step, void *table, void *resource);
extern void route_object_draw_plain_wrapped(RouteIdleWanderTaskRecord *record);

void route_idle_wander_task(RouteIdleWanderTaskTask *task) {
    RouteIdleWanderTaskRecord *record;
    RouteIdleWanderTaskPoint point;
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
        goto done;
    }
    record = task->record_24;
    if (record == 0) {
        goto done;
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
        goto cleanup;
    case 6:
        goto state_6;
    case 0xFF:
        goto cleanup;
    case 0xFE:
    default:
        goto done;
    }

state_0:
    resource = record->resource_100;
    new_resource = 0;
    if (record != 0) {
        if (route_controller_record20_active(record) != 0) {
            new_resource = record->container_1C8->resource_20;
        } else {
            new_resource = record->resource_100;
        }
    }
    record->resource_100 = new_resource;
    if (route_record100_active(record) != 0) {
        texture_cache_register_list(record->resource_100);
    }
    result = 0;
    if (record != 0) {
        if (&point != 0) {
            if (route_parameter_count_above(record, 0x0B) != 0 && route_parameter_count_above(record, 0x0C) != 0) {
                RouteIdleWanderTaskData *point_data;

                point_data = record->container_1C8->data_10;
                point.x = point_data->point_x_30;
                point.y = point_data->point_y_34;
            } else {
                point.x = 0;
                point.y = 0;
            }
        }
        parameter = 0;
        if (route_parameter_count_at_least(record, 0x0F) != 0) {
            parameter = 0;
            if (route_parameter_count_above(record, 0x0E) != 0) {
                parameter = record->container_1C8->data_10->frame_00 - 0x0E;
            }
        }
        step = 0;
        if (route_parameter_count_at_least(record, 0x0F) != 0) {
            step = 0;
            if (route_parameter_count_above(record, 0x0D) != 0) {
                step = record->container_1C8->data_10->step_38;
            }
        }
        table = 0;
        if (route_parameter_count_at_least(record, 0x0F) != 0) {
            table = 0;
            if (route_parameter_count_above(record, 0x0E) != 0) {
                table = (s32)record->container_1C8->data_10 + 0x3C;
            }
        }
        result = route_object_start_texture_animation(record, &point, parameter, step, (void *)table,
                             resource);
    }
    task->state_19 = (result == 1) ? 1 : 6;
    actor_script_state_create(task);
    if (task->state_19 == 6) {
        goto done;
    }
    ship_route_select_pointer(record, 4);
    record->handle_EC = actor_record_motion_entry(record, 1);
    saved = lbl_80349B34;
    if (route_parameter_count_at_least(record, 0x0F) != 0) {
        saved = route_table_value_fraction_twin(record, 0x08);
    }
    record->value_190 = saved;
    parameter = 0;
    if (route_parameter_count_at_least(record, 0x0F) != 0) {
        parameter = 0;
        switch (record->container_1C8->data_10->kind_28) {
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
    record->half_16E = (s16)parameter;

state_1:
    random = 0;
    if (route_parameter_count_at_least(record, 0x0F) != 0) {
        random = 0;
        if (route_parameter_count_above(record, 0x0A) != 0) {
            duration = record->container_1C8->data_10->duration_2C;
            random = duration < 0 ? 0 : duration;
        }
    }
    record->timer_180 = random;
    task->state_19 = 2;

state_2:
    if (script_actor_step(record) == 0) {
        random = record->timer_180;
        if (random > 0) {
            random -= 1;
        }
        record->timer_180 = random;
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
    if (record != 0) {
        if (record != 0) {
            record->value_18C = lbl_80349B34;
            record->value_198 = 0;
            route_object_restart_frame_animation(record, 0);
        }
        saved = lbl_80349B34;
        if (route_parameter_count_at_least(record, 0x0F) != 0) {
            saved = route_table_value_fraction_twin(record, 0x08);
        }
        record->value_190 = saved;
    }
    task->state_19 = 4;

state_4:
    if (script_actor_step(record) == 0) {
        route_update_detailed_draw_and_animate(record);
        if (record->animation_1B0->state_08 == 1) {
            task->state_19 = 1;
        }
    }
    goto done;

cleanup:
    actor_script_state_free(record);
    if (record != 0) {
        if (record->animation_1B0 != 0) {
            record->animation_1B0->value_04 = 0;
            texture_slot_free_allocation(record->animation_1B0);
            record->animation_1B0 = 0;
        }
        if (record->resource_1AC != 0) {
            texture_slot_release(uv_manager, record->resource_1AC);
            record->resource_1AC = 0;
        }
    }
    if (route_record100_active(record) != 0) {
        texture_cache_release_list(record->resource_100, 0);
    }
    route_task_release(task);
    goto done;

state_6:
    route_object_draw_plain_wrapped(record);

done:
    ;
}
