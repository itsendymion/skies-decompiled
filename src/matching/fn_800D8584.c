typedef signed int s32;
typedef unsigned int u32;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
typedef double f64;

typedef struct ProximityEventObjectTaskTask ProximityEventObjectTaskTask;
typedef struct ProximityEventObjectTaskRoute ProximityEventObjectTaskRoute;
typedef struct ProximityEventObjectTaskGate ProximityEventObjectTaskGate;
typedef struct ProximityEventObjectTaskVec3f ProximityEventObjectTaskVec3f;
typedef struct ProximityEventObjectTaskVec3i ProximityEventObjectTaskVec3i;
typedef struct ProximityEventObjectTaskGlobal ProximityEventObjectTaskGlobal;
typedef struct ProximityEventObjectTaskControllerData ProximityEventObjectTaskControllerData;
typedef struct ProximityEventObjectTaskController ProximityEventObjectTaskController;
typedef struct ProximityEventObjectTaskList ProximityEventObjectTaskList;

struct ProximityEventObjectTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x06];
    f32 field_20;
    ProximityEventObjectTaskRoute *route_24;
};

struct ProximityEventObjectTaskVec3f {
    f32 x;
    f32 y;
    f32 z;
};

struct ProximityEventObjectTaskVec3i {
    s32 x;
    s32 y;
    s32 z;
};

struct ProximityEventObjectTaskGlobal {
    u8 pad_00[0x38];
    ProximityEventObjectTaskVec3f position;
};

struct ProximityEventObjectTaskGate {
    s32 value_00;
};

struct ProximityEventObjectTaskControllerData {
    u32 id_00;
    u8 pad_04[0x20];
    s32 value_24;
    f32 x_28;
    f32 y_2C;
    s32 dx_30;
    s32 dy_34;
    s32 dz_38;
    s32 flag_3C;
    f32 min_distance_40;
    f32 max_distance_44;
};

struct ProximityEventObjectTaskController {
    u8 pad_00[0x10];
    ProximityEventObjectTaskControllerData *data_10;
    u8 pad_14[0x08];
    ProximityEventObjectTaskList *data_1C;
};

struct ProximityEventObjectTaskList {
    s32 count_00;
    u8 pad_04[0x04];
    s32 value_08;
};

struct ProximityEventObjectTaskRoute {
    u8 pad_00[0x08];
    s32 field_08;
    f32 field_0C;
    f32 field_10;
    u8 pad_14[0x08];
    f32 field_1C;
    u8 pad_20[0x18];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
    s32 route44;
    s32 route48;
    s32 route4C;
    u8 pad_50[0x94];
    void *object_E4;
    u8 pad_E8[0x04];
    s32 field_EC;
    u8 pad_F0[0x10];
    void *object_100;
    f32 backup_x_104;
    f32 backup_y_108;
    f32 backup_z_10C;
    u8 pad_110[0x5A];
    u8 byte_16A;
    u8 byte_16B;
    u8 pad_16C[0x50];
    void *resource_1BC;
    u8 pad_1C0[0x08];
    ProximityEventObjectTaskController *controller_1C8;
    u8 pad_1CC[0x20];
    s8 value_1EC;
    u8 pad_1ED[0x1F];
    s32 value_20C;
    u8 pad_210[0x50];
    ProximityEventObjectTaskGate *gate_260;
};

extern ProximityEventObjectTaskGlobal *player_actor;
extern s32 player_ship_placed;
extern const f32 lbl_80349570;
extern const f32 lbl_80349574;
extern const f32 lbl_8034957C;
extern const f32 lbl_80349580;
extern f32 view_near;
extern f32 fog_near;
extern f32 fog_far;
extern unsigned int event_flag_bits[];
extern const char faded_sorted_scripted_actor_message[];

extern void texcoord_scroll_tree(void *object, s32 x, s32 z);
extern void route_task_release(ProximityEventObjectTaskTask *task);
extern void actor_script_state_free(ProximityEventObjectTaskRoute *route);
extern void actor_script_state_create(ProximityEventObjectTaskTask *task);
extern void actor_poll_sync_record(ProximityEventObjectTaskRoute *route);
extern s32 script_actor_step(ProximityEventObjectTaskRoute *route);
extern void clip_planes_pop(void);
extern void clip_planes_push(void);
extern void debug_print_compiled_out(const char *message, ...);
extern void route_object_draw_with_textures(ProximityEventObjectTaskRoute *route);
extern void collision_list_unlink(void *resource);
extern void collision_sorted_node_insert(void *resource);
extern void texture_cache_release_list(void *object, s32 value);
extern void texture_cache_register_list(void *object);
extern void view_set_near_far(f32, f32);

static inline f32 absolute_float(f32 value) {
    if (value < 0.0f) {
        value = -value;
    }
    return value;
}

#pragma fp_contract on
void proximity_event_object_task(ProximityEventObjectTaskTask *task) {
    ProximityEventObjectTaskControllerData *data;
    ProximityEventObjectTaskRoute *route;
    ProximityEventObjectTaskVec3f point;

    route = task->route_24;
    data = route->controller_1C8->data_10;
    if (player_actor == 0) return;
    if (task->state_19 != 0xFF && player_ship_placed == 0) return;

    clip_planes_push();
    fog_near = view_near;
    fog_far = lbl_80349570;
    view_set_near_far(view_near, lbl_80349570);

    switch (task->state_19) {
    case 0:
        if (route->controller_1C8->data_10->id_00 != 0x11) {
            debug_print_compiled_out(faded_sorted_scripted_actor_message);
        }
        if (route->object_100 != 0) {
            texture_cache_register_list(route->object_100);
        }
        route->field_0C = lbl_80349574;
        route->field_10 = lbl_80349570;
        route->field_08 = data->value_24;
        actor_script_state_create(task);
        {
            ProximityEventObjectTaskList *list = route->controller_1C8->data_1C;
            route->field_EC = list->count_00 > 1 ? list->value_08 : 0;
        }
        task->state_19 = 1;
        break;
    case 1:
        if (data->flag_3C != -1) {
            u32 event = (u32)data->flag_3C;
            u32 event_active =
                event_flag_bits[event >> 5] & (1U << (event & 0x1FU));

            event_active = event_active != 0;
            if (event_active == 0) {
                if (route->resource_1BC != 0) {
                    collision_list_unlink(route->resource_1BC);
                }
                route->value_20C = 1;
                task->state_19 = 2;
                break;
            }
        }
        {
            point.x = absolute_float(player_actor->position.x - route->x_38);
            point.z = absolute_float(player_actor->position.z - route->z_40);
            point.x = point.x < (lbl_8034957C - point.x)
                          ? point.x : (lbl_8034957C - point.x);
            point.z = point.z < (lbl_80349580 - point.z)
                          ? point.z : (lbl_80349580 - point.z);
            point.y = absolute_float(player_actor->position.y - route->y_3C);
            point.x =
                point.x > (point.y > point.z ? point.y : point.z)
                    ? point.x
                    : (point.y > point.z ? point.y : point.z);
            if (point.x < data->min_distance_40) {
                break;
            }
            if (point.x > data->max_distance_44) {
                route->field_1C = 0.0f;
            } else {
                route->field_1C = (point.x - data->max_distance_44) /
                    (data->max_distance_44 - data->min_distance_40);
            }
        }
        actor_poll_sync_record(route);
        texcoord_scroll_tree(route->object_E4,
                    (s32)data->x_28, (s32)data->y_2C);
        route->route44 += data->dx_30;
        route->route48 += data->dy_34;
        route->route4C += data->dz_38;
        if (script_actor_step(route) == 0) {
            route_object_draw_with_textures(route);
        }
        break;
    case 2:
        if (data->flag_3C != -1) {
            u32 event = (u32)data->flag_3C;
            u32 event_active =
                event_flag_bits[event >> 5] & (1U << (event & 0x1FU));

            event_active = event_active != 0;
            if (event_active == 0) {
                break;
            }
        }
        if (route->resource_1BC != 0) {
            collision_sorted_node_insert(route->resource_1BC);
        }
        route->value_20C = 0;
        task->state_19 = 1;
        break;
    case 0xFF:
        if (route->value_20C != 0 && route->resource_1BC != 0) {
            collision_sorted_node_insert(route->resource_1BC);
        }
        if (route->object_100 != 0) {
            texture_cache_release_list(route->object_100, 0);
        }
        actor_script_state_free(route);
        route_task_release(task);
        break;
    }
    clip_planes_pop();
}
