typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Route5800Task Route5800Task;
typedef struct Route5800Record Route5800Record;
typedef struct Route5800Resource Route5800Resource;
typedef struct Route5800Data Route5800Data;
typedef struct Route5800Container Route5800Container;
typedef struct Route5800Animation Route5800Animation;

typedef struct Route5800Point {
    s16 x;
    s16 y;
} Route5800Point;

struct Route5800Task {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    Route5800Record *record_24;
};

struct Route5800Data {
    s32 frame_00;
    u8 pad_04[0x24];
    s32 kind_28;
    s32 duration_2C;
    s32 repeat_30;
    u32 advance_34;
    u8 pad_38[0x10];
    s32 point_x_48;
    s32 point_y_4C;
    s32 step_50;
    s32 table_54;
};

struct Route5800Container {
    u8 pad_00[0x10];
    Route5800Data *data_10;
    u8 pad_14[0x0C];
    void *resource_20;
};

struct Route5800Resource {
    u8 pad_00[0x08];
    void *field_08;
};

struct Route5800Animation {
    u8 pad_00[0x04];
    s32 value_04;
    s32 state_08;
};

struct Route5800Record {
    u8 pad_000[0xEC];
    void *handle_EC;
    u8 pad_0F0[0x10];
    Route5800Resource *resource_100;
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
    Route5800Animation *animation_1B0;
    u8 pad_1B4[0x14];
    Route5800Container *container_1C8;
};

extern const f32 lbl_80349B34;
extern const f32 lbl_80349B70;
extern const f32 lbl_80349B90;
__declspec(section ".sdata") extern const char uv_manager[];

extern s32 route_controller_record20_active(Route5800Record *record);
extern s32 route_record100_active(Route5800Record *record);
extern s32 route_parameter_count_above(Route5800Record *record, s32 index);
extern s32 route_parameter_count_at_least(Route5800Record *record, s32 index);
extern void *actor_record_motion_entry(Route5800Record *record, s32 index);
extern f32 route_table_value_fraction_twin(Route5800Record *record, s32 index);
extern void actor_script_state_create(Route5800Task *task);
extern void ship_route_select_pointer(Route5800Record *record, s32 index);
extern s32 script_actor_step(Route5800Record *record);
extern void route_object_restart_frame_animation(Route5800Record *record, s16 index);
extern void route_update_detailed_draw_and_animate(Route5800Record *record);
extern void route_update_detailed_draw_and_advance(Route5800Record *record);
extern s32 route_actor_animated_pause_step(Route5800Record *record);
extern void actor_script_state_free(Route5800Record *record);
extern void texture_slot_free_allocation(void *animation);
extern void texture_slot_release(const char *pool, void *resource);
extern void texture_cache_register_list(void *resource);
extern void texture_cache_release_list(void *resource, s32 mode);
extern s32 game_rand(void);
extern void route_task_release(Route5800Task *task);
extern s32 route_object_start_texture_animation(Route5800Record *record, Route5800Point *point,
                       s32 frame, s32 step, void *table, void *resource);
extern void route_object_draw_plain_wrapped(Route5800Record *record);

static inline u32 route_step(Route5800Record *record)
{
    u32 step = 0;
    if (route_parameter_count_at_least(record, 0x15) != 0) {
        step = 0;
        if (route_parameter_count_above(record, 0x13) != 0) step = record->container_1C8->data_10->step_50;
    }
    return step;
}
static inline s32 route_kind(Route5800Record *record)
{
    s32 kind = 0;
    if (route_parameter_count_at_least(record, 0x15) != 0) {
        kind = 0;
        switch (record->container_1C8->data_10->kind_28) {
        case 0:
            break;
        case 1:
            kind = 2;
            break;
        case 2:
            kind = 3;
            break;
        case 3:
            kind = 4;
            break;
        case 4:
            kind = 1;
            break;
        }
    }
    return kind;
}
static inline s32 route_duration(Route5800Record *record)
{
    s32 duration = 0;
    if (route_parameter_count_at_least(record, 0x15) != 0) duration = record->container_1C8->data_10->duration_2C;
    return duration;
}
static inline s32 route_repeat(Route5800Record *record)
{
    s32 duration = 0;
    if (route_parameter_count_at_least(record, 0x15) != 0) duration = record->container_1C8->data_10->repeat_30;
    return duration;
}
static inline f32 route_speed(Route5800Record *record)
{
    f32 speed = lbl_80349B34;
    if (route_parameter_count_at_least(record, 0x15) != 0) speed = route_table_value_fraction_twin(record, 8);
    return speed;
}
static inline s32 route_advance(Route5800Record *record)
{
    s32 advance = 0;
    if (route_parameter_count_at_least(record, 0x15) != 0) {
        if (record->container_1C8->data_10->advance_34 != 0) advance = 1;
    }
    return advance;
}
static inline s32 wait_elapsed(Route5800Record *record)
{
    s32 result = 1;
    s32 timer;
    if (record != 0) {
        result = 0;
        if (script_actor_step(record) == 0) {
            if (route_advance(record)) route_update_detailed_draw_and_advance(record);
            timer = record->timer_180;
            if (timer > 0) timer--;
            record->timer_180 = timer;
            if (timer <= 0) result = 1;
        }
    }
    return result;
}

static inline void route_restart(Route5800Record *record)
{
    if (record != 0) {
        record->value_18C = lbl_80349B34;
        record->value_198 = 0;
        route_object_restart_frame_animation(record, 0);
        record->value_190 = route_speed(record);
        record->timer_180 = route_repeat(record);
    }
}
static inline void *route_resource(Route5800Record *record)
{
    void *resource = 0;
    if (record != 0) {
        if (route_controller_record20_active(record) != 0) {
            resource = record->container_1C8->resource_20;
        } else {
            resource = record->resource_100;
        }
    }
    return resource;
}
static inline void route_point(Route5800Record *record, Route5800Point *point)
{
    if (point != 0) {
        if (route_parameter_count_above(record, 0x11) != 0 && route_parameter_count_above(record, 0x12) != 0) {
            Route5800Data *data;

            data = record->container_1C8->data_10;
            point->x = data->point_x_48;
            point->y = data->point_y_4C;
        } else {
            point->x = 0;
            point->y = 0;
        }
    }
}
void route_patrol_task(Route5800Task *task)
{
    Route5800Record *record;
    Route5800Point point;
    s32 parameter;
    s32 step;
    void *table;
    void *resource;
    s32 result;

    if (task == 0) {
        return;
    }
    record = task->record_24;
    if (record == 0) {
        return;
    }
    switch (task->state_19) {
    case 0:
        resource = record->resource_100;
        record->resource_100 = route_resource(record);
        if (route_record100_active(record) != 0) {
            texture_cache_register_list(record->resource_100);
        }
        result = 0;
        if (record != 0) {
            route_point(record, &point);
            parameter = 0;
            if (route_parameter_count_at_least(record, 0x15) != 0) {
                parameter = 0;
                if (route_parameter_count_above(record, 0x14) != 0) {
                    parameter = record->container_1C8->data_10->frame_00 - 0x14;
                }
            }
            step = 0;
            if (route_parameter_count_at_least(record, 0x15) != 0) {
                step = 0;
                if (route_parameter_count_above(record, 0x13) != 0) {
                    step = record->container_1C8->data_10->step_50;
                }
            }
            table = 0;
            if (route_parameter_count_at_least(record, 0x15) != 0) {
                table = 0;
                if (route_parameter_count_above(record, 0x14) != 0) {
                    table = &record->container_1C8->data_10->table_54;
                }
            }
            result = route_object_start_texture_animation(record, &point, parameter, step, table,
                                 resource);
        }
        if (result == 0) task->state_19 = 6;
        actor_script_state_create(task);
        if (task->state_19 == 6) {
            break;
        }
        if (route_step(record) == 0) ship_route_select_pointer(record, 3);
        else ship_route_select_pointer(record, 4);
        record->handle_EC = actor_record_motion_entry(record, 1);
        record->value_190 = lbl_80349B34;
        record->half_16E = (s16)route_kind(record);
        record->timer_180 = route_duration(record);
        if (record->timer_180 > 0) {
            if (wait_elapsed(record)) task->state_19 = 2;
            else task->state_19 = 4;
            break;
        }
        task->state_19 = 2;
        /* fall through */
    case 2:
        route_restart(record);
        task->state_19 = 3;
        /* fall through */
    case 3:
        if (route_actor_animated_pause_step(record) != 0) task->state_19 = record->timer_180 <= 0 ? 2 : 4;
        break;
    case 4:
        if (wait_elapsed(record)) task->state_19 = 2;
        break;
    case 5:
    case 0xFF:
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
        break;
    case 6:
        route_object_draw_plain_wrapped(record);
        break;
    case 0xFE:
        break;
    }
}
