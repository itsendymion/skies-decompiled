/* route_gate_task: route gate state machine driven by a six-entry callback table
 * (housein2_handler_task / housein1_handler_task pass their tables). GC/1.3
 * -use_lmw_stmw on. The id helpers reuse the accepted sibling bodies
 * (gate_id_hundreds hundreds, route_id_tens_digit digit, gate_id_block direction) behind the
 * route_has_controller guard, as in gate_threshold_task. */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn800DF74CContext {
    u8 bytes_00[0x28];
} Fn800DF74CContext;

typedef struct Fn800DF74CResource {
    u8 pad_00[4];
    void *data_04;
} Fn800DF74CResource;

typedef struct Fn800DF74CControllerData {
    u8 pad_00[0x24];
    u32 value_24;
} Fn800DF74CControllerData;

typedef struct Fn800DF74CController {
    u8 pad_00[4];
    u32 id_04;
    u8 pad_08[8];
    Fn800DF74CControllerData *data_10;
} Fn800DF74CController;

typedef struct Fn800DF74CRecord {
    u8 pad_00[8];
    s8 *link_08;
    s32 busy_0C;
} Fn800DF74CRecord;

typedef struct Fn800DF74CRoute {
    u8 pad_000[0x1C];
    f32 progress_1C;
    u8 pad_020[0x54];
    s16 mode_74;
    u8 pad_076[0x8A];
    Fn800DF74CResource *resource_100;
    u8 pad_104[0x7C];
    s32 timer_180;
    u8 pad_184[0x38];
    void **callback_1BC;
    u8 pad_1C0[8];
    Fn800DF74CController *controller_1C8;
    u8 pad_1CC[0x20];
    s8 enabled_1EC;
    s8 threshold_1ED;
    s8 target_1EE;
    u8 pad_1EF[0x4D];
    s8 *link_23C;
    u8 pad_240[0x10];
    f32 step_250;
} Fn800DF74CRoute;

typedef struct Fn800DF74CTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[6];
    f32 value_20;
    Fn800DF74CRoute *route_24;
} Fn800DF74CTask;

typedef void (*Fn800DF74CHandler)(Fn800DF74CRoute *route);
typedef s32 (*Fn800DF74CQuery)(Fn800DF74CRoute *route);

typedef struct Fn800DF74CCallbacks {
    Fn800DF74CHandler init_00;
    Fn800DF74CHandler arrive_04;
    Fn800DF74CHandler start_08;
    Fn800DF74CHandler finish_0C;
    Fn800DF74CHandler leave_10;
    Fn800DF74CQuery ready_14;
} Fn800DF74CCallbacks;

extern const f32 lbl_803496A0;
extern const f32 lbl_803496A4;
extern const f32 lbl_803496A8;

extern s32 route_has_controller(Fn800DF74CRoute *route);
extern s32 route_parameter_count_at_least(Fn800DF74CRoute *route, s32 kind);
extern Fn800DF74CRecord *field_record_find_lowest(s32 kind, s32 id);
extern void gate_record_decode(Fn800DF74CRecord *record, s8 *enabled, s8 *threshold, s8 *target);
extern s32 unit_value_step_to_end(f32 *progress, f32 step);
extern void draw_context_copy_current(Fn800DF74CContext *context);
extern s32 draw_context_push(Fn800DF74CContext *context);
extern void draw_context_pop(s32 mode);
extern void route_object_draw_with_textures(Fn800DF74CRoute *route);
extern void texture_cache_register_list(Fn800DF74CResource *resource);
extern void texture_cache_release_list(Fn800DF74CResource *resource, s32 mode);
extern void object_param_block_set_defaults(s32 mode, Fn800DF74CRoute *route);
extern void collision_callback_id_is_one(void);
extern void collision_list_unlink(void **callback);
extern void collision_sorted_node_insert(void **callback);
extern void route_task_release(Fn800DF74CTask *task);

static inline s32 fn_800DF74C_has_id(Fn800DF74CRoute *route)
{
    s32 result;
    u32 id;

    result = 0;
    if (route_has_controller(route) != 0) {
        result = 0;
        id = route->controller_1C8->id_04;
        if (id >= 0x4E20U && id < 0x6FB7U) {
            result = 1;
        }
    }
    return result;
}

static inline s32 id_hundreds(u32 id)
{
    s32 in_range;
    s32 result;
    result = -1;
    in_range = 0;
    if (id >= 0x4E20 && id < 0x6FB7) {
        in_range = 1;
    }
    if (in_range != 0) {
        if (id < 0x59D8) {
            id -= 0x4E20;
        } else if (id < 0x6590) {
            id -= 0x59D8;
        } else {
            id -= 0x6590;
        }
        result = (id % 10000) / 100;
    }
    return result;
}

static inline s32 route_hundreds(Fn800DF74CRoute *route)
{
    s32 result = -1;
    if (route_has_controller(route) != 0) {
        result = id_hundreds(route->controller_1C8->id_04);
    }
    return result;
}

static inline Fn800DF74CRecord *fn_800DF74C_record(Fn800DF74CRoute *route, s32 kind)
{
    Fn800DF74CRecord *record;

    record = 0;
    if (fn_800DF74C_has_id(route) != 0 && route_parameter_count_at_least(route, 9) != 0) {
        record = field_record_find_lowest(kind, route_hundreds(route));
    }
    return record;
}

static inline s32 id_direction(u32 id)
{
    s32 result = -1;
    s32 in_range = 0;
    if (id >= 0x4E20 && id < 0x6FB7) {
        in_range = 1;
    }
    if (in_range != 0) {
        result = id >= 0x59D8;
    }
    return result;
}

static inline s32 id_digit(u32 id)
{
    s32 in_range;
    s32 result;
    result = -1;
    in_range = 0;
    if (id >= 0x4E20 && id < 0x6FB7) {
        in_range = 1;
    }
    if (in_range != 0) {
        result = (id % 100) / 10;
    }
    return result;
}

static inline s32 route_digit(Fn800DF74CRoute *route)
{
    s32 result = -1;
    if (route_has_controller(route) != 0) {
        result = id_digit(route->controller_1C8->id_04);
    }
    return result;
}

static inline s32 route_direction(Fn800DF74CRoute *route)
{
    s32 result = -1;
    if (route_has_controller(route) != 0) {
        result = id_direction(route->controller_1C8->id_04);
    }
    return result;
}

static inline s32 fn_800DF74C_reached(Fn800DF74CRoute *route, s32 threshold)
{
    s32 digit;
    s32 direction;
    s32 result;

    digit = route_digit(route);
    direction = route_direction(route);
    result = 0;
    if (digit > 0) {
        if ((direction == 0 && digit >= threshold) || (direction == 1 && digit > threshold)) {
            result = 1;
        }
    }
    return result;
}

static inline s32 fn_800DF74C_on_target(Fn800DF74CRoute *route)
{
    s32 result;

    result = 0;
    if (route_parameter_count_at_least(route, 9) != 0 && route->target_1EE == route->controller_1C8->data_10->value_24) {
        result = 1;
    }
    return result;
}

static inline void fn_800DF74C_set_step(Fn800DF74CRoute *route, f32 step)
{
    if (route != 0) {
        route->step_250 = step;
    }
}

static inline void fn_800DF74C_release(Fn800DF74CRoute *route, s8 *link)
{
    if (route != 0) {
        route->link_23C = 0;
    }
    if (link != 0) {
        *link = 2;
    }
}

static inline void fn_800DF74C_attach(Fn800DF74CRoute *route, s8 *link)
{
    if (route != 0) {
        route->link_23C = link;
        if (link != 0) {
            *link = 1;
        }
    } else {
        fn_800DF74C_release(route, link);
    }
}

static inline void fn_800DF74C_try_attach(Fn800DF74CRoute *route, Fn800DF74CRecord *record)
{
    s8 *link;
    s32 busy;

    link = record->link_08;
    busy = record->busy_0C;
    if (link != 0) {
        switch (busy) {
        case 0:
            if (route->link_23C == 0 && *link == 0) {
                fn_800DF74C_attach(route, link);
            }
            break;
        }
    }
}

static inline void fn_800DF74C_draw(Fn800DF74CRoute *route)
{
    Fn800DF74CContext context;

    if (route != 0) {
        if (route->resource_100 == 0 || route->resource_100->data_04 == 0) {
            draw_context_copy_current(&context);
            draw_context_push(&context);
            route_object_draw_with_textures(route);
            draw_context_pop(0);
        } else {
            route_object_draw_with_textures(route);
        }
    }
}

static inline void fn_800DF74C_cleanup(Fn800DF74CTask *task)
{
    Fn800DF74CResource *resource;

    if (task != 0 && task->route_24 != 0) {
        resource = task->route_24->resource_100;
        if (resource != 0 && resource->data_04 != 0) {
            texture_cache_release_list(resource, 0);
        }
        route_task_release(task);
    }
}

static inline Fn800DF74CRoute *fn_800DF74C_task_route(Fn800DF74CTask *task)
{
    Fn800DF74CRoute *route;

    route = task->route_24;
    return route;
}

void route_gate_task(void *id, Fn800DF74CCallbacks *callbacks)
{
    Fn800DF74CTask *task = id;
    Fn800DF74CRoute *route;
    Fn800DF74CRecord *record;
    s32 valid;
    s32 ready;

    if (task == 0) {
        return;
    }
    route = fn_800DF74C_task_route(task);
    if (route == 0) {
        return;
    }
    valid = 0;
    if (callbacks != 0 && callbacks->init_00 != 0 && callbacks->arrive_04 != 0 && callbacks->start_08 != 0 &&
        callbacks->finish_0C != 0 && callbacks->leave_10 != 0 && callbacks->ready_14 != 0) {
        valid = 1;
    }
    if (valid == 0) {
        return;
    }

    record = fn_800DF74C_record(route, 7);
    if (route != 0 && record != 0) {
        gate_record_decode(record, &route->enabled_1EC, &route->threshold_1ED, &route->target_1EE);
    }

    switch (task->state_19) {
    case 0:
        if (route->resource_100 != 0 && route->resource_100->data_04 != 0) {
            texture_cache_register_list(route->resource_100);
        }
        if (route != 0) {
            object_param_block_set_defaults(0, route);
            route->mode_74 = 5;
            route->timer_180 = 0;
            route->link_23C = 0;
            if (route->callback_1BC != 0) {
                *route->callback_1BC = collision_callback_id_is_one;
            }
        }
        callbacks->init_00(route);
        task->state_19 = 1;
        task->value_20 = lbl_803496A8;
    case 1:
        if (route->enabled_1EC != 0) {
            s32 threshold = route->threshold_1ED;
            if (fn_800DF74C_reached(route, threshold) == 0) {
                task->state_19 = 6;
            } else {
                fn_800DF74C_set_step(route, lbl_803496A0);
                if (fn_800DF74C_on_target(route) != 0) {
                    callbacks->arrive_04(route);
                    task->state_19 = 3;
                } else {
                    task->state_19 = 2;
                }
            }
            collision_list_unlink(route->callback_1BC);
        }
        fn_800DF74C_draw(route);
        break;
    case 2:
        if (unit_value_step_to_end(&route->progress_1C, route->step_250) != 0) {
            task->state_19 = 4;
        }
        fn_800DF74C_draw(route);
        break;
    case 3:
        ready = callbacks->ready_14(route);
        if (ready != 0) {
            callbacks->start_08(route);
        }
        if (unit_value_step_to_end(&route->progress_1C, route->step_250) != 0 && ready != 0) {
            task->state_19 = 4;
        }
        fn_800DF74C_draw(route);
        break;
    case 4:
        if (route->enabled_1EC != 0) {
            s32 threshold = route->threshold_1ED;
            if (fn_800DF74C_reached(route, threshold) != 0) {
                break;
            }
        }
        fn_800DF74C_set_step(route, lbl_803496A4);
        callbacks->leave_10(route);
        if (route->enabled_1EC == 0) {
            if (fn_800DF74C_on_target(route) != 0) {
                task->state_19 = 8;
            } else {
                task->state_19 = 7;
            }
        } else {
            task->state_19 = 5;
        }
        break;
    case 5:
        if (unit_value_step_to_end(&route->progress_1C, route->step_250) != 0) {
            task->state_19 = 6;
        }
        fn_800DF74C_draw(route);
        break;
    case 6:
        if (route->enabled_1EC == 0) {
            fn_800DF74C_set_step(route, lbl_803496A4);
            callbacks->leave_10(route);
            task->state_19 = 7;
        } else {
            s32 threshold = route->threshold_1ED;
            if (fn_800DF74C_reached(route, threshold) != 0) {
                fn_800DF74C_set_step(route, lbl_803496A0);
                callbacks->leave_10(route);
                task->state_19 = 2;
            }
        }
        fn_800DF74C_draw(route);
        break;
    case 7:
        if (unit_value_step_to_end(&route->progress_1C, route->step_250) != 0) {
            collision_sorted_node_insert(route->callback_1BC);
            task->state_19 = 1;
        }
        fn_800DF74C_draw(route);
        break;
    case 8:
        callbacks->start_08(route);
        route->timer_180 = 30;
        task->state_19 = 9;
    case 9:
        if (route->link_23C == 0) {
            record = fn_800DF74C_record(route, 10);
            if (route != 0 && record != 0) {
                fn_800DF74C_try_attach(route, record);
            }
        }
        route->timer_180 = route->timer_180 > 0 ? route->timer_180 - 1 : route->timer_180;
        if (unit_value_step_to_end(&route->progress_1C, route->step_250) != 0 && route->timer_180 <= 0) {
            task->state_19 = 10;
        }
        fn_800DF74C_draw(route);
        break;
    case 10:
        callbacks->finish_0C(route);
        task->state_19 = 11;
    case 11:
        if (callbacks->ready_14(route) != 0) {
            collision_sorted_node_insert(route->callback_1BC);
            callbacks->leave_10(route);
            if (route != 0) {
                fn_800DF74C_release(route, route->link_23C);
            }
            task->state_19 = 1;
        }
        fn_800DF74C_draw(route);
        break;
    case 13:
    case 0xFF:
        fn_800DF74C_cleanup(task);
        break;
    case 0xFE:
        break;
    }
}
