typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Vec3i {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;

typedef struct FadedSortedScriptedActorTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x06];
    f32 field_20;
    void *route_24;
} FadedSortedScriptedActorTaskTask;

typedef struct FadedSortedScriptedActorTaskGate {
    s32 value_00;
} FadedSortedScriptedActorTaskGate;

typedef struct FadedSortedScriptedActorTaskResource {
    u32 state_00;
    u8 pad_04[0x10];
    s32 flags_14;
    u8 pad_18[0x0C];
    s32 field_24;
    f32 field_28;
    f32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    f32 field_40;
    f32 field_44;
} FadedSortedScriptedActorTaskResource;

typedef struct FadedSortedScriptedActorTaskConfig {
    s32 state_00;
    s32 value_04;
    s32 value_08;
} FadedSortedScriptedActorTaskConfig;

typedef struct FadedSortedScriptedActorTaskMotion {
    u8 pad_00[0x10];
    FadedSortedScriptedActorTaskResource *resource_10;
    u8 pad_14[0x08];
    FadedSortedScriptedActorTaskConfig *resource_1C;
} FadedSortedScriptedActorTaskMotion;

typedef struct FadedSortedScriptedActorTaskRoute {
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
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    u8 pad_50[0x94];
    void *field_E4;
    u8 pad_E8[0x04];
    s32 field_EC;
    u8 pad_F0[0x10];
    void *resource_100;
    f32 x_104;
    f32 y_108;
    f32 z_10C;
    u8 pad_110[0x5A];
    u8 byte_16A;
    u8 byte_16B;
    u8 pad_16C[0x50];
    void *resource_1BC;
    u8 pad_1C0[0x08];
    FadedSortedScriptedActorTaskMotion *motion_1C8;
    u8 pad_1CC[0x20];
    s8 state_1EC;
    u8 pad_1ED[0x1F];
    s32 field_20C;
    u8 pad_210[0x50];
    FadedSortedScriptedActorTaskGate *gate_260;
} FadedSortedScriptedActorTaskRoute;

typedef struct FadedSortedScriptedActorTaskGlobal {
    u8 pad_00[0x38];
    Vec3f position;
} FadedSortedScriptedActorTaskGlobal;

extern FadedSortedScriptedActorTaskGlobal *player_actor;
extern f32 view_near;
extern f32 fog_near;
extern f32 fog_far;
extern const f32 lbl_80349570;
extern const f32 lbl_80349574;
extern const f32 lbl_80349578;
extern const f32 lbl_8034957C;
extern const f32 lbl_80349580;
extern const f64 lbl_80349598;
extern const f32 lbl_8034958C;
extern const f32 lbl_803495A0;
extern const f32 lbl_803495A4;
extern s32 player_ship_placed;
extern u32 event_flag_bits[];
extern char faded_sorted_scripted_actor_message[];

extern void texcoord_scroll_tree(void *, s32, s32);
extern void grid_cell_centre(const Vec3f *, Vec3f *);
extern void world_cell_centre_position(const Vec3i *, Vec3f *);
extern void grid_cell_steps(const Vec3f *, Vec3i *);
extern void route_task_release(FadedSortedScriptedActorTaskTask *);
extern s32 script_actor_step(FadedSortedScriptedActorTaskRoute *);
extern void actor_script_state_free(FadedSortedScriptedActorTaskRoute *);
extern void actor_script_state_create(FadedSortedScriptedActorTaskTask *);
extern void actor_poll_sync_record(FadedSortedScriptedActorTaskRoute *);
extern void clip_planes_pop(void);
extern void clip_planes_push(void);
extern void debug_print_compiled_out(void *, ...);
extern void route_object_draw_with_textures(FadedSortedScriptedActorTaskRoute *);
extern void collision_list_unlink(void *);
extern void collision_sorted_node_insert(void *);
extern void texture_cache_release_list(void *, s32);
extern void texture_cache_register_list(void *);
extern void render_matrix_transform_point(s32, const Vec3f *, Vec3f *);
extern void view_set_near_far(f32, f32);

#pragma fp_contract on
static inline f32 absolute_float(f32 value) {
    if (value < 0.0f) {
        value = -value;
    }
    return value;
}

void faded_sorted_scripted_actor_task(FadedSortedScriptedActorTaskTask *task) {
    FadedSortedScriptedActorTaskResource *resource;
    FadedSortedScriptedActorTaskRoute *route;
    Vec3i coords;
    Vec3f point;
    Vec3f result;
    s32 value;
    u32 event_active;

    route = (FadedSortedScriptedActorTaskRoute *)task->route_24;
    resource = ((FadedSortedScriptedActorTaskMotion *)route->motion_1C8)->resource_10;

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
    fog_far = lbl_80349570;
    view_set_near_far(view_near, lbl_80349570);

    switch (task->state_19) {
    case 0:
        route->state_1EC = 1;
        if (((FadedSortedScriptedActorTaskMotion *)route->motion_1C8)->resource_10->state_00 != 0x11) {
            debug_print_compiled_out(faded_sorted_scripted_actor_message);
        }
        if (route->resource_100 != 0) {
            texture_cache_register_list(route->resource_100);
        }
        route->field_0C = lbl_80349574;
        route->field_10 = lbl_80349570;
        route->field_08 = resource->field_24;
        route->x_38 -= point.x;
        route->z_40 -= point.z;
        route->x_104 = route->x_38;
        route->y_108 = route->y_3C;
        route->z_10C = route->z_40;
        actor_script_state_create(task);
        value = ((FadedSortedScriptedActorTaskMotion *)route->motion_1C8)->resource_1C->state_00;
        if (value > 1) {
            value = ((FadedSortedScriptedActorTaskMotion *)route->motion_1C8)->resource_1C->value_08;
        } else {
            value = 0;
        }
        route->field_EC = value;
        ((FadedSortedScriptedActorTaskMotion *)route->motion_1C8)->resource_10->flags_14 |= 1;
        task->field_20 = lbl_803495A0;
        task->state_19 = 1;
        break;
    case 1:
        if (resource->field_3C != -1) {
            event_active =
                event_flag_bits[(u32)resource->field_3C >> 5] &
                (1U << ((u32)resource->field_3C & 0x1F));
            event_active = (u32)(-event_active | event_active) >> 31;
            if (event_active == 0) {
                if (route->resource_1BC != 0) {
                    collision_list_unlink(route->resource_1BC);
                }
                route->field_20C = 1;
                task->state_19 = 2;
                break;
            }
        }
        grid_cell_centre(&player_actor->position, &point);
        route->x_38 = route->x_104 + point.x -
                     lbl_8034958C * (f32)coords.x;
        route->y_3C = route->y_108;
        route->z_40 = route->z_10C + point.z -
                     lbl_8034958C * (f32)coords.z;
        actor_poll_sync_record(route);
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
            if (distance_max < resource->field_40) {
                break;
            }
            if (distance_max > resource->field_44) {
                route->field_1C = 0.0f;
            } else {
                route->field_1C =
                    (distance_max - resource->field_44) /
                    (resource->field_44 - resource->field_40);
            }
        }
        texcoord_scroll_tree(route->field_E4,
                    (s32)resource->field_28, (s32)resource->field_2C);
        route->field_44 += resource->field_30;
        route->field_48 += resource->field_34;
        route->field_4C += resource->field_38;
        if (script_actor_step(route) == 0) {
            route_object_draw_with_textures(route);
        }
        render_matrix_transform_point(0, (const Vec3f *)&route->x_38, &result);
        task->field_20 = result.z * lbl_803495A4 + lbl_803495A0;
        break;
    case 2:
        if (resource->field_3C != -1) {
            event_active =
                event_flag_bits[(u32)resource->field_3C >> 5] &
                (1U << ((u32)resource->field_3C & 0x1F));
            event_active = (u32)(-event_active | event_active) >> 31;
            if (event_active == 0) {
                break;
            }
        }
        if (route->resource_1BC != 0) {
            collision_sorted_node_insert(route->resource_1BC);
        }
        route->field_20C = 0;
        task->state_19 = 1;
        break;
    case 0xFF:
        if (route->field_20C != 0 && route->resource_1BC != 0) {
            collision_sorted_node_insert(route->resource_1BC);
        }
        if (route->state_1EC != 0) {
            if (route->resource_100 != 0) {
                texture_cache_release_list(route->resource_100, 0);
            }
            actor_script_state_free(route);
        }
        route_task_release(task);
        break;
    }
    clip_planes_pop();
}
