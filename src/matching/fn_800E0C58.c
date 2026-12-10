typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Values { int count; int values[1]; } Values;
typedef struct Controller { u32 unknown; u32 id; u8 unknown08[8]; Values *values; } Controller;
typedef struct Model { u32 unknown; void *data; } Model;
typedef struct Route {
    u8 unknown00[0x1C]; float value;
    u8 unknown20[0x54]; short mode;
    u8 unknown76[0x8A]; Model *model;
    u8 unknown104[0x76]; u16 id;
    u8 unknown17C[0x4C]; Controller *controller;
    u8 unknown1CC[0x20]; s8 enabled, threshold, secondary;
    u8 unknown1EF[0x61]; float delta;
} Route;
typedef struct Task { u8 unknown[0x19]; u8 state; u8 unknown1A[6]; float time; Route *route; } Task;
typedef struct Context { u32 words[10]; } Context;
extern int route_parameter_count_at_least(Route *, u32);
extern int route_has_controller(Route *);
extern void *field_record_find_lowest(u32,u32);
extern void gate_record_decode(void *,s8 *,s8 *,s8 *);
extern int texture_cache_register_list(Model *);
extern void object_param_block_set_defaults(int,Route *);
extern int route_entry_condition_mode(Route *);
extern void draw_context_copy_current(Context *);
extern int draw_context_push(Context *);
extern int draw_context_pop(Context *);
extern void route_object_draw_with_textures(Route *);
extern int unit_value_step_to_end(float *,float);
extern int texture_cache_release_list(Model *,int);
extern void route_task_release(Task *);
extern const float lbl_80349698,lbl_803496A0,lbl_803496A4,lbl_803496A8;
static inline int id_in_range(u32 value) {
    int result = 0;
    if (value >= 0x4e20U && value < 0x6fb7U) {
        result = 1;
    }
    return result;
}
static inline int id_direction(u32 arg0) {
    int result = -1;
    int in_range = 0;
    if (arg0 >= 0x4E20 && arg0 < 0x6FB7) {
        in_range = 1;
    }
    if (in_range != 0) {
        result = arg0 >= 0x59D8;
    }
    return result;
}
static inline int id_digit(u32 arg0) {
    int in_range;
    int result;
    result = -1;
    in_range = 0;
    if (arg0 >= 0x4E20 && arg0 < 0x6FB7) {
        in_range = 1;
    }
    if (in_range != 0) {
        result = (arg0 % 100) / 10;
    }
    return result;
}
static inline int id_hundreds(u32 arg0) {
    int in_range;
    int result;
    result = -1;
    in_range = 0;
    if (arg0 >= 0x4E20 && arg0 < 0x6FB7) {
        in_range = 1;
    }
    if (in_range != 0) {
        if (arg0 < 0x59D8) {
            arg0 -= 0x4E20;
        } else if (arg0 < 0x6590) {
            arg0 -= 0x59D8;
        } else {
            arg0 -= 0x6590;
        }
        result = (arg0 % 10000) / 100;
    }
    return result;
}
static inline int route_has_id(Route *route) {
    int result = 0;
    if (route_has_controller(route) != 0) {
        result = id_in_range(route->controller->id);
    }
    return result;
}
static inline int route_hundreds(Route *route) {
    int result = -1;
    if (route_has_controller(route) != 0) {
        result = id_hundreds(route->controller->id);
    }
    return result;
}
static inline int route_digit(Route *route) {
    int result = -1;
    if (route_has_controller(route) != 0) {
        result = id_digit(route->controller->id);
    }
    return result;
}
static inline int route_direction(Route *route) {
    int result = -1;
    if (route_has_controller(route) != 0) {
        result = id_direction(route->controller->id);
    }
    return result;
}
static inline void *lookup_record(Route *route) {
    void *result = 0;
    if (route_has_id(route) != 0) {
        result = field_record_find_lowest(7, route_hundreds(route));
    }
    return result;
}
static inline int threshold_compare(int mode, int value, int threshold) {
    int result = 0;
    if (value > 0) {
        if ((mode == 0 && value >= threshold) || (mode == 1 && value > threshold)) {
            result = 1;
        }
    }
    return result;
}
static inline int threshold_met(Route *route, int threshold) {
    return threshold_compare(route_direction(route), route_digit(route), threshold);
}
static inline void update_values(Route *route, void *record) {
    if (route) { if (record) gate_record_decode(record,&route->enabled,&route->threshold,&route->secondary); }
}
static inline void set_delta(Route *route,float delta) { if (route) route->delta=delta; }
static inline void render(Route *route) {
    Context context;
    if (route) {
        if (!route->model || !route->model->data) {
            draw_context_copy_current(&context); draw_context_push(&context);
            route_object_draw_with_textures(route); draw_context_pop(0);
        } else route_object_draw_with_textures(route);
    }
}
static inline void destroy(Task *task) {
    if (task && task->route) {
        Model *model=task->route->model;
        if (model && model->data) texture_cache_release_list(model,0);
        route_task_release(task);
    }
}
static inline void refresh_values(Route *route) {
    void *record=0;
    if (route_parameter_count_at_least(route,8)) record=lookup_record(route);
    update_values(route,record);
}
void gate_threshold_task(Task *task) {
    Route *route;
    if (!task) return;
    route=task->route;
    if (!route) return;
    refresh_values(route);
    switch ((int)task->state) {
    case 0:
        if (route->model && route->model->data) texture_cache_register_list(route->model);
        object_param_block_set_defaults(0,route);
        route->mode=5;
        task->state=1;
    case 1:
        if (!route_entry_condition_mode(route)) break;
        task->state=2;
    case 2:
        if (route->enabled && threshold_met(route,route->threshold)) {
            set_delta(route,lbl_803496A0);
            task->state=3;
            if (route->id<0x59D8) {
                Values *values=route->controller->values;
                int delay=values->count>3?values->values[3]:0;
                task->time=delay>0?(float)-delay:lbl_803496A8;
            }
        }
        render(route);
        break;
    case 3:
        if (unit_value_step_to_end(&route->value,route->delta)) task->state=4;
        render(route);
        break;
    case 4:
        if (!route->enabled || !threshold_met(route,route->threshold)) {
            set_delta(route,lbl_803496A4);
            task->state=5;
        }
        break;
    case 5:
        if (unit_value_step_to_end(&route->value,route->delta)) {task->state=2;task->time=lbl_80349698;}
        render(route);
        break;
    case 7: case 255: destroy(task); break;
    case 254: break;
    }
}
