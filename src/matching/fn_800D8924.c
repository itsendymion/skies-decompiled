/* Matches retail. */
typedef signed int s32;
typedef unsigned int u32;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
typedef double f64;

typedef struct FadedScriptedActorTaskTask FadedScriptedActorTaskTask;
typedef struct FadedScriptedActorTaskRoute FadedScriptedActorTaskRoute;
typedef struct FadedScriptedActorTaskGate FadedScriptedActorTaskGate;
typedef struct FadedScriptedActorTaskVec3f FadedScriptedActorTaskVec3f;
typedef struct FadedScriptedActorTaskVec3i FadedScriptedActorTaskVec3i;
typedef struct FadedScriptedActorTaskGlobal FadedScriptedActorTaskGlobal;
typedef struct FadedScriptedActorTaskControllerData FadedScriptedActorTaskControllerData;
typedef struct FadedScriptedActorTaskController FadedScriptedActorTaskController;
typedef struct FadedScriptedActorTaskList FadedScriptedActorTaskList;

struct FadedScriptedActorTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x06];
    f32 field_20;
    FadedScriptedActorTaskRoute *route_24;
};

struct FadedScriptedActorTaskVec3f {
    f32 x;
    f32 y;
    f32 z;
};

struct FadedScriptedActorTaskVec3i {
    s32 x;
    s32 y;
    s32 z;
};

struct FadedScriptedActorTaskGlobal {
    u8 pad_00[0x38];
    FadedScriptedActorTaskVec3f position;
};

struct FadedScriptedActorTaskGate {
    s32 value_00;
};

struct FadedScriptedActorTaskControllerData {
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

struct FadedScriptedActorTaskController {
    u8 pad_00[0x10];
    FadedScriptedActorTaskControllerData *data_10;
    u8 pad_14[0x08];
    FadedScriptedActorTaskList *data_1C;
};

struct FadedScriptedActorTaskList {
    s32 count_00;
    u8 pad_04[0x04];
    s32 value_08;
};

struct FadedScriptedActorTaskRoute {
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
    FadedScriptedActorTaskController *controller_1C8;
    u8 pad_1CC[0x20];
    s8 value_1EC;
    u8 pad_1ED[0x1F];
    s32 value_20C;
    u8 pad_210[0x50];
    FadedScriptedActorTaskGate *gate_260;
};

extern FadedScriptedActorTaskGlobal *player_actor;
extern s32 player_input_diverted;
extern s32 player_ship_placed;
extern const f32 lbl_80349570;
extern const f32 lbl_80349574;
extern const f32 lbl_80349578;
extern const f32 lbl_8034957C;
extern const f32 lbl_80349580;
extern const f32 lbl_80349584;
extern f32 view_near;
extern f32 fog_near;
extern f32 fog_far;
extern f64 lbl_80349598;
extern const f32 lbl_80349588;
extern const f32 lbl_8034958C;
extern f32 lbl_80349590;
extern unsigned int event_flag_bits[];
extern const char faded_scripted_actor_message[];

extern void texcoord_scroll_tree(void *object, s32 x, s32 z);
extern void grid_cell_centre(const FadedScriptedActorTaskVec3f *input,
                        FadedScriptedActorTaskVec3f *output);
extern void world_cell_centre_position(const FadedScriptedActorTaskVec3i *input,
                        FadedScriptedActorTaskVec3f *output);
extern void grid_cell_steps(const FadedScriptedActorTaskVec3f *input,
                        FadedScriptedActorTaskVec3i *output);
extern void route_task_release(FadedScriptedActorTaskTask *task);
extern void actor_script_state_free(FadedScriptedActorTaskRoute *route);
extern void actor_script_state_create(FadedScriptedActorTaskTask *task);
extern void actor_poll_sync_record(FadedScriptedActorTaskRoute *route);
extern s32 script_actor_step(FadedScriptedActorTaskRoute *route);
extern void clip_planes_pop(void);
extern void clip_planes_push(void);
extern void debug_print_compiled_out(const char *message, ...);
extern void route_object_draw_with_textures(FadedScriptedActorTaskRoute *route);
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
void faded_scripted_actor_task(FadedScriptedActorTaskTask *task) {
    FadedScriptedActorTaskControllerData *data;
    FadedScriptedActorTaskRoute *route;
    FadedScriptedActorTaskVec3i coords;
    FadedScriptedActorTaskVec3f point;
    f32 grid_scale;

    route = task->route_24;
    data = route->controller_1C8->data_10;
    coords.x = route->byte_16A;
    coords.y = 0;
    coords.z = route->byte_16B;
    world_cell_centre_position(&coords, &point);

    if (player_actor != 0) {
        grid_cell_steps(&player_actor->position, &coords);
    } else {
        return;
    }

    if (route->gate_260->value_00 != 0) {
        task->state_19 = 0xFF;
    } else {
        if (player_actor == 0) {
            return;
        }
        if (task->state_19 != 0xFF && player_ship_placed == 0) {
            return;
        }
    }

    clip_planes_push();
    fog_near = view_near;
    fog_far = lbl_80349584;
    view_set_near_far(view_near, lbl_80349584);

    switch (task->state_19) {
    case 0:
        route->value_1EC = 1;
        if (route->controller_1C8->data_10->id_00 != 0x11) {
            debug_print_compiled_out(faded_scripted_actor_message);
        }
        if (route->object_100 != 0) {
            texture_cache_register_list(route->object_100);
        }
        route->field_0C = lbl_80349574;
        route->field_10 = lbl_80349570;
        route->field_08 = data->value_24;
        route->x_38 -= point.x;
        route->z_40 -= point.z;
        route->backup_x_104 = route->x_38;
        route->backup_y_108 = route->y_3C;
        route->backup_z_10C = route->z_40;
        actor_script_state_create(task);
        {
            FadedScriptedActorTaskList *list = route->controller_1C8->data_1C;
            route->field_EC = list->count_00 > 1 ? list->value_08 : 0;
        }
        task->field_20 = (task->state_19 = 1, lbl_80349588);
        break;
    case 1:
        if (data->flag_3C != -1) {
            u32 event = (u32)data->flag_3C;
            u32 event_active =
                event_flag_bits[event >> 5] & (1U << (event & 0x1FU));

            event_active = (u32)(-event_active | event_active) >> 31;
            if (event_active == 0) {
                if (route->resource_1BC != 0) {
                    collision_list_unlink(route->resource_1BC);
                }
                route->value_20C = 1;
                task->state_19 = 2;
                break;
            }
        }
        grid_cell_centre(&player_actor->position, &point);
        grid_scale = lbl_8034958C;
        route->x_38 = route->backup_x_104 + point.x -
                      grid_scale * (f32)coords.x;
        route->y_3C = route->backup_y_108;
        route->z_40 = route->backup_z_10C + point.z -
                      grid_scale * (f32)coords.z;
        {
            f32 distance_max;

            point.x = absolute_float(player_actor->position.x - route->x_38);
            point.z = absolute_float(player_actor->position.z - route->z_40);
            point.x = point.x < (lbl_8034957C - point.x)
                          ? point.x : (lbl_8034957C - point.x);
            point.z = point.z < (lbl_80349580 - point.z)
                          ? point.z : (lbl_80349580 - point.z);
            point.y = absolute_float(player_actor->position.y - route->y_3C);
            distance_max =
                point.x > (point.y > point.z ? point.y : point.z)
                    ? point.x
                    : (point.y > point.z ? point.y : point.z);
            if (distance_max < data->min_distance_40) {
                route->field_1C = lbl_80349590;
            } else {
                if (distance_max > data->max_distance_44) {
                    break;
                }
                route->field_1C =
                    (data->min_distance_40 - distance_max) /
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

            event_active = (u32)(-event_active | event_active) >> 31;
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
        if (route->value_1EC != 0) {
            if (route->object_100 != 0) {
                texture_cache_release_list(route->object_100, 0);
            }
            actor_script_state_free(route);
        }
        route_task_release(task);
        break;
    }
    clip_planes_pop();
}
