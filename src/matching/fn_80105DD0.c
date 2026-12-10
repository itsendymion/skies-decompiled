typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct Task Task;
typedef struct Record Record;
typedef struct Resource Resource;
typedef struct Data Data;
typedef struct Container Container;
typedef struct Animation Animation;

typedef struct Point {
    s16 x;
    s16 y;
} Point;

struct Task {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    Record *record_24;
};

struct Data {
    s32 frame_00;
    u8 pad_04[0x24];
    s32 kind_28;
    s32 duration_2C;
    s32 point_x_30;
    s32 point_y_34;
    s32 step_38;
    s32 table_3C;
};

struct Container {
    u8 pad_00[0x10];
    Data *data_10;
    u8 pad_14[0x0C];
    void *resource_20;
};

struct Resource {
    u8 pad_00[0x08];
    void *field_08;
};

struct Animation {
    u8 pad_00[0x04];
    s32 value_04;
    s32 state_08;
    s16 value_0C;
};

struct Record {
    u8 pad_000[0xEC];
    void *resource_EC;
    u8 pad_0F0[0x10];
    Resource *resource_100;
    u8 pad_104[0x6A];
    s16 kind_16E;
    u8 pad_170[0x10];
    s32 timer_180;
    u8 pad_184[0x08];
    f32 value_18C;
    f32 value_190;
    u8 pad_194[0x04];
    s32 value_198;
    u8 pad_19C[0x10];
    void *resource_1AC;
    Animation *animation_1B0;
    u8 pad_1B4[0x14];
    Container *container_1C8;
    u8 pad_1CC[0x30];
    s16 value_1FC;
    u8 pad_1FE[0x52];
    f32 value_250;
};

extern const f32 lbl_80349B34;
extern const double lbl_80349B58;
extern const f32 lbl_80349B70;
extern const f32 lbl_80349B90;
__declspec(section ".sdata") extern const char uv_manager[];

extern s32 route_controller_record20_active(Record *record);
extern s32 route_record100_active(Record *record);
extern s32 route_parameter_count_above(Record *record, s32 index);
extern s32 route_parameter_count_at_least(Record *record, s32 index);
extern void *actor_record_motion_entry(Record *record, s32 index);
extern f32 route_table_value_fraction_twin(Record *record, s32 index);
extern void actor_script_state_create(Task *task);
extern void ship_route_select_pointer(Record *record, s32 index);
extern s32 script_actor_step(Record *record);
extern void route_object_restart_frame_animation(Record *record, s16 index);
extern void route_update_detailed_draw_and_animate(Record *record);
extern void route_update_detailed_draw_and_advance(Record *record);
extern void actor_script_state_free(Record *record);
extern void texture_slot_free_allocation(Animation *animation);
extern void texture_slot_release(const char *pool, void *resource);
extern void texture_cache_register_list(void *resource);
extern void texture_cache_release_list(void *resource, s32 mode);
extern s32 game_rand(void);
extern void route_task_release(Task *task);
extern s32 route_object_start_texture_animation(Record *record, Point *point, s32 frame, s32 step,
                       void *table, void *resource);
extern void route_object_draw_plain_wrapped(Record *record);

void route_wander_resumable_task(Task *task)
{
    s32 duration;
    s32 kind;
    s32 frame;
    s32 state;
    s32 step;
    s32 result;
    f32 value;
    Data *data;
    Point point;
    s32 route_value;
    Record *record;
    void *original_resource;

    if (task == 0) {
        goto done;
    }
    record = task->record_24;
    if (record == 0) {
        goto done;
    }

    state = task->state_19;
    if (state == 6) goto state_6;
    if (state >= 6) goto state_ge_6;
    if (state == 2) goto state_2;
    if (state >= 2) goto state_ge_2;
    if (state == 0) goto state_0;
    if (state >= 0) goto state_1;
    goto done;

state_ge_2:
    if (state == 4) goto state_4;
    if (state >= 4) goto state_5;
    goto state_3;

state_ge_6:
    if (state == 0xFE) goto done;
    if (state < 0xFE) {
        if (state == 9) goto state_9;
        if (state >= 9) goto done;
        if (state >= 8) goto cleanup;
        goto state_7;
    }
    if (state >= 0x100) goto done;
    goto cleanup;

state_0:
    original_resource = record->resource_100;
    {
        void *active_resource = 0;

        if (record != 0) {
            if (route_controller_record20_active(record) != 0) {
                active_resource = record->container_1C8->resource_20;
            } else {
                active_resource = record->resource_100;
            }
        }
        record->resource_100 = active_resource;
    }
    if (route_record100_active(record) != 0) {
        texture_cache_register_list(record->resource_100);
    }

    result = 0;
    if (record != 0) {
        if (&point != 0) {
            if (route_parameter_count_above(record, 0x0B) != 0 &&
                route_parameter_count_above(record, 0x0C) != 0) {
                data = record->container_1C8->data_10;
                point.x = data->point_x_30;
                point.y = data->point_y_34;
            } else {
                point.x = 0;
                point.y = 0;
            }
        }
        frame = 0;
        if (route_parameter_count_at_least(record, 0x0F) != 0) {
            frame = 0;
            if (route_parameter_count_above(record, 0x0E) != 0) {
                frame = record->container_1C8->data_10->frame_00 - 0x0E;
            }
        }
        step = 0;
        if (route_parameter_count_at_least(record, 0x0F) != 0) {
            step = 0;
            if (route_parameter_count_above(record, 0x0D) != 0) {
                step = record->container_1C8->data_10->step_38;
            }
        }
        route_value = 0;
        if (route_parameter_count_at_least(record, 0x0F) != 0) {
            route_value = 0;
            if (route_parameter_count_above(record, 0x0E) != 0) {
                route_value = (s32)&record->container_1C8->data_10->table_3C;
            }
        }
        result = route_object_start_texture_animation(record, &point, frame, step, (void *)route_value,
                             original_resource);
    }
    task->state_19 = result == 1 ? 1 : 9;
    actor_script_state_create(task);
    if (task->state_19 == 9) goto done;

    record->value_250 = lbl_80349B34;
    record->value_1FC = 0;
    ship_route_select_pointer(record, 4);
    record->resource_EC = actor_record_motion_entry(record, 1);
    value = lbl_80349B34;
    if (route_parameter_count_at_least(record, 0x0F) != 0) {
        value = route_table_value_fraction_twin(record, 8);
    }
    record->value_190 = value;

    {
        kind = 0;

        if (route_parameter_count_at_least(record, 0x0F) != 0) {
            data = record->container_1C8->data_10;
            kind = 0;
            switch (data->kind_28) {
            case 0: break;
            case 1: kind = 2; break;
            case 2: kind = 3; break;
            case 3: kind = 4; break;
            case 4: kind = 1; break;
            default: break;
            }
        }
        record->kind_16E = kind;
    }
state_1:
    {
        route_value = 0;

        if (route_parameter_count_at_least(record, 0x0F) != 0) {
            route_value = 0;
            if (route_parameter_count_above(record, 0x0A) != 0) {
                duration = record->container_1C8->data_10->duration_2C;
                route_value = duration < 0 ? 0 : duration;
            }
        }
        record->timer_180 = route_value;
    }
    task->state_19 = 2;

state_2:
    {
    s32 countdown;
    f32 random_value;
    if (script_actor_step(record) != 0) goto done;
    countdown = record->timer_180;
    if (countdown > 0) countdown--;
    record->timer_180 = countdown;
    if (countdown > 0) goto done;
    random_value = lbl_80349B70 * (f32)game_rand();
    if (random_value < lbl_80349B90) {
        task->state_19 = 3;
        goto done;
    }
    task->state_19 = 1;
    goto done;
    }

state_3:
    if (record != 0) {
        if (record != 0) {
            record->value_18C = lbl_80349B34;
            record->value_198 = 0;
            route_object_restart_frame_animation(record, 0);
        }
        value = lbl_80349B34;
        if (route_parameter_count_at_least(record, 0x0F) != 0) {
            value = route_table_value_fraction_twin(record, 8);
        }
        record->value_190 = value;
    }
    task->state_19 = 4;

state_4:
    if (script_actor_step(record) != 0) goto done;
    if (record != 0) {
        record->value_250 = record->value_18C;
        if (record->animation_1B0 != 0) {
            record->value_1FC = record->animation_1B0->value_0C;
        }
    }
    route_update_detailed_draw_and_animate(record);
    if (record->animation_1B0->state_08 == 0 && record->value_198 == 1) {
        record->value_198 = 0;
    }
    if (record->animation_1B0->state_08 != 1) goto done;
    if (record != 0) {
        record->value_18C = record->value_250;
        route_object_restart_frame_animation(record, record->value_1FC);
    }
    task->state_19 = 5;
    goto done;

state_5:
    if (record != 0) {
        record->value_198 = 0;
        record->value_190 = lbl_80349B34;
    }
    task->state_19 = 6;

state_6:
    {
        route_value = 0;

        if (route_parameter_count_at_least(record, 0x0F) != 0) {
            route_value = 0;
            if (route_parameter_count_above(record, 0x0A) != 0) {
                duration = record->container_1C8->data_10->duration_2C;
                route_value = duration < 0 ? 0 : duration;
            }
        }
        record->timer_180 = route_value;
    }
    task->state_19 = 7;

state_7:
    {
    s32 countdown;
    f32 random_value;
    if (script_actor_step(record) != 0) goto done;
    route_update_detailed_draw_and_advance(record);
    countdown = record->timer_180;
    if (countdown > 0) countdown--;
    record->timer_180 = countdown;
    if (countdown > 0) goto done;
    random_value = lbl_80349B70 * (f32)game_rand();
    if (random_value < lbl_80349B90) {
        task->state_19 = 3;
        goto done;
    }
    task->state_19 = 6;
    goto done;
    }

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

state_9:
    route_object_draw_plain_wrapped(record);

done:
    ;
}
