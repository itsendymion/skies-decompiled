typedef signed int s32;
typedef signed char s8;
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;
typedef double f64;

typedef struct CuedScriptedActorTaskVec3f {
    f32 x;
    f32 y;
    f32 z;
} CuedScriptedActorTaskVec3f;

typedef struct CuedScriptedActorTaskVec3i {
    s32 x;
    s32 y;
    s32 z;
} CuedScriptedActorTaskVec3i;

typedef struct CuedScriptedActorTaskEntry {
    u32 count;
    s32 id;
    s32 value_08;
    s32 value_0C;
    s32 value_10;
    u32 flags_14;
    u8 pad_18[0x0C];
    void *resource;
    f32 speed;
    union {
        f32 turn;
        s32 flags;
    } turn_or_flags;
    s32 value_30;
    s32 value_34;
    s32 value_38;
    s32 event;
    u8 pad_40[0x10];
    s32 value_50;
} CuedScriptedActorTaskEntry;

typedef struct CuedScriptedActorTaskSub {
    s32 count;
    u8 pad_04[0x04];
    s32 value;
} CuedScriptedActorTaskSub;

typedef struct CuedScriptedActorTaskController {
    u8 pad_00[0x10];
    CuedScriptedActorTaskEntry *entry;
    u8 pad_14[0x08];
    CuedScriptedActorTaskSub *sub;
} CuedScriptedActorTaskController;

typedef struct CuedScriptedActorTaskGate {
    s32 value;
} CuedScriptedActorTaskGate;

typedef struct CuedScriptedActorTaskRoute {
    u8 pad_00[0x0C];
    f32 field_0C;
    f32 field_10;
    u8 pad_14[0x18];
    s32 field_2C;
    u8 pad_30[0x08];
    f32 x;
    f32 y;
    f32 z;
    u8 pad_44[0xA0];
    void *resource_E4;
    u8 pad_E8[0x04];
    s32 state_0EC;
    u8 pad_0F0[0x10];
    void *resource_100;
    f32 base_x;
    f32 base_y;
    f32 base_z;
    u8 pad_110[0x5A];
    u8 grid_x;
    u8 grid_z;
    u8 pad_16C[0x0A];
    u16 flags_176;
    u8 pad_178[0x02];
    u16 type_17A;
    u8 pad_17C[0x40];
    void *resource_1BC;
    u8 pad_1C0[0x08];
    CuedScriptedActorTaskController *controller_1C8;
    u8 pad_1CC[0x20];
    s8 active_1EC;
    u8 pad_1ED[0x0F];
    u8 pad_1FC[0x10];
    s32 state_20C;
    u8 pad_210[0x50];
    CuedScriptedActorTaskGate *gate_260;
} CuedScriptedActorTaskRoute;

typedef struct CuedScriptedActorTaskTask {
    u8 pad_00[0x19];
    u8 state;
    u8 pad_1A[0x06];
    f32 value;
    CuedScriptedActorTaskRoute *route;
} CuedScriptedActorTaskTask;

typedef struct CuedScriptedActorTaskGlobal {
    u8 pad_00[0x38];
    CuedScriptedActorTaskVec3f position;
} CuedScriptedActorTaskGlobal;

extern CuedScriptedActorTaskGlobal *player_actor;
extern f32 view_near;
extern f32 fog_near;
extern f32 fog_far;
extern const f32 lbl_80349570;
extern const f32 lbl_80349574;
extern const f32 lbl_80349578;
extern const f32 lbl_8034957C;
extern const f32 lbl_80349580;
extern const f64 lbl_80349598;
extern const f32 lbl_80349584;
extern const f32 lbl_8034958C;
extern const f32 lbl_803495A0;
extern const f32 lbl_803495A4;
extern const f32 lbl_803495A8;
extern const f32 lbl_803495AC;
extern const f32 lbl_803495B0;
extern const f32 lbl_803495B4;
extern const f32 lbl_803495B8;
extern const f32 lbl_803495BC;
extern u32 event_flag_bits[];
extern unsigned char live_camera[];
extern const char cued_scripted_actor_message[];

extern void texcoord_scroll_tree(void *arg0, s32 arg1, s32 arg2);
extern void grid_cell_centre(const CuedScriptedActorTaskVec3f *input,
                        CuedScriptedActorTaskVec3f *output);
extern void world_cell_centre_position(const CuedScriptedActorTaskVec3i *input,
                        CuedScriptedActorTaskVec3f *output);
extern void grid_cell_steps(const CuedScriptedActorTaskVec3f *input,
                        CuedScriptedActorTaskVec3i *output);
extern void sound_category_nearest_distance(s32 arg0, f32 arg1);
extern void route_task_release(CuedScriptedActorTaskTask *task);
extern s32 script_actor_step(CuedScriptedActorTaskRoute *route);
extern void actor_script_state_free(CuedScriptedActorTaskRoute *route);
extern void actor_script_state_create(CuedScriptedActorTaskTask *task);
extern void actor_poll_sync_record(CuedScriptedActorTaskRoute *route);
extern void clip_planes_pop(void);
extern void clip_planes_push(void);
extern void debug_print_compiled_out(const char *message, ...);
extern void route_object_draw_with_textures(CuedScriptedActorTaskRoute *route);
extern void collision_list_unlink(void *arg0);
extern void collision_sorted_node_insert(void *arg0);
extern void texture_cache_release_list(void *arg0, s32 arg1);
extern void texture_cache_register_list(void *arg0);
extern void render_matrix_transform_point(s32 arg0, const CuedScriptedActorTaskVec3f *a,
                        CuedScriptedActorTaskVec3f *b);
extern void view_set_near_far(f32 first, f32 second);

static inline f32 absolute_float(f32 value) {
    if (value < 0.0f) {
        value = -value;
    }
    return value;
}

#pragma fp_contract on
void cued_scripted_actor_task(CuedScriptedActorTaskTask *task) {
    CuedScriptedActorTaskEntry *entry;
    CuedScriptedActorTaskRoute *route = task->route;
    CuedScriptedActorTaskController *controller = route->controller_1C8;
    CuedScriptedActorTaskVec3i coords;
    CuedScriptedActorTaskVec3f point;
    CuedScriptedActorTaskVec3f output;
    CuedScriptedActorTaskVec3f *position;
    f32 distance;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 grid_scale;
    u16 type;
    s32 count;
    s32 mode_value;
    u32 flags;

    entry = controller->entry;
    coords.x = route->grid_x;
    coords.y = 0;
    coords.z = route->grid_z;
    world_cell_centre_position(&coords, &point);

    if (player_actor != 0) {
        grid_cell_steps(&player_actor->position, &coords);
    } else {
        return;
    }

    if (route->gate_260->value != 0) {
        task->state = 0xFF;
    } else if (player_actor == 0) {
        return;
    }

    clip_planes_push();
    fog_near = view_near;
    fog_far = lbl_80349570;
    view_set_near_far(view_near, lbl_80349570);

    switch (task->state) {
    case 0:
        route->active_1EC = 1;
        if (route->controller_1C8->entry->count < 15) {
            debug_print_compiled_out(cued_scripted_actor_message);
        }
        if (route->resource_100 != 0) {
            texture_cache_register_list(route->resource_100);
        }
        route->field_0C = lbl_80349574;
        route->field_10 = lbl_80349570;
        *(void **)((u8 *)route + 0x08) = entry->resource;
        route->x -= point.x;
        route->z -= point.z;
        route->base_x = route->x;
        route->base_y = route->y;
        route->base_z = route->z;
        actor_script_state_create(task);
        route->state_0EC = route->controller_1C8->sub->count > 1
                               ? route->controller_1C8->sub->value : 0;
        count = route->controller_1C8->entry->count;
        mode_value = count > 3 ? route->controller_1C8->entry->value_10 : 0;
        flags = count > 4 ? route->controller_1C8->entry->flags_14 : 0;
        if ((flags & 4) != 0) {
            task->value = *(f32 *)(live_camera + 0x14) > lbl_803495B0
                              ? lbl_803495A8 : lbl_803495AC;
        } else if (mode_value > 0) {
            task->value = (f32)-mode_value;
        } else if (mode_value == 0) {
            task->value = lbl_803495B4;
        }
        route->flags_176 |= 0x2000;
        controller = route->controller_1C8;
        entry = controller->entry;
        count = entry->count;
        flags = count > 4 ? entry->flags_14 : 0;
        route->field_2C = ((flags >> 5) & 1) ^ 1;
        task->state = 1;
        break;
    case 1:
        if (entry->event != -1) {
            u32 event = (u32)entry->event;
            u32 event_active = event_flag_bits[event >> 5] &
                               (1U << (event & 0x1FU));
            event_active = (u32)(-event_active | event_active) >> 31;
            if (event_active == 0) {
                if (route->resource_1BC != 0) {
                    collision_list_unlink(route->resource_1BC);
                }
                route->state_20C = 1;
                task->state = 2;
                break;
            }
        }
        grid_cell_centre(&player_actor->position, &point);
        grid_scale = lbl_8034958C;
        route->x = route->base_x + point.x -
                   grid_scale * (f32)coords.x;
        route->y = route->base_y;
        route->z = route->base_z + point.z -
                   grid_scale * (f32)coords.z;
        actor_poll_sync_record(route);
        texcoord_scroll_tree(route->resource_E4,
                    (s32)entry->speed, (s32)entry->turn_or_flags.turn);
        *(s32 *)((u8 *)route + 0x44) += entry->value_30;
        *(s32 *)((u8 *)route + 0x48) += entry->value_34;
        *(s32 *)((u8 *)route + 0x4C) += entry->value_38;
        controller = route->controller_1C8;
        entry = controller->entry;
        if (entry->value_10 > 2) {
            position = &player_actor->position;
            dx = absolute_float(route->x - position->x);
            dy = absolute_float(route->y - position->y);
            dz = absolute_float(route->z - position->z);
            dx = dx < (lbl_8034957C - dx) ? dx : (lbl_8034957C - dx);
            dz = dz < (lbl_80349580 - dz) ? dz : (lbl_80349580 - dz);
            distance = dx > (dy > dz ? dy : dz)
                           ? dx : (dy > dz ? dy : dz);
            sound_category_nearest_distance(entry->value_10, distance);
        }
        if (script_actor_step(route) == 0) {
            type = route->type_17A & 0xFFFEU;
            if (type == 0x3A6) {
                if (player_actor->position.x > lbl_803495B8 ||
                    player_actor->position.z < lbl_80349584) {
                    break;
                }
            } else if (type == 0x3A4) {
                if (player_actor->position.x < lbl_803495BC ||
                    player_actor->position.z < lbl_803495B8) {
                    break;
                }
            }
            route_object_draw_with_textures(route);
        }
        controller = route->controller_1C8;
        entry = controller->entry;
        count = entry->count;
        flags = count > 4 ? entry->flags_14 : 0;
        if ((flags & 4) != 0) {
            task->value = *(f32 *)(live_camera + 0x14) > lbl_803495B0
                              ? lbl_803495A8 : lbl_803495AC;
        } else {
            mode_value = count > 3 ? entry->value_10 : 0;
            if (mode_value != 0) {
                break;
            }
            render_matrix_transform_point(0, (const CuedScriptedActorTaskVec3f *)&route->x, &output);
            task->value = output.z * lbl_803495A4 + lbl_803495B4;
        }
        break;
    case 2:
        if (entry->event != -1) {
            u32 event = (u32)entry->event;
            u32 event_active = event_flag_bits[event >> 5] &
                               (1U << (event & 0x1FU));
            event_active = (u32)(-event_active | event_active) >> 31;
            if (event_active == 0) {
                break;
            }
        }
        if (route->resource_1BC != 0) {
            collision_sorted_node_insert(route->resource_1BC);
        }
        route->state_20C = 0;
        task->state = 1;
        break;
    case 0xFF:
        if (route->state_20C != 0 && route->resource_1BC != 0) {
            collision_sorted_node_insert(route->resource_1BC);
        }
        if (route->active_1EC != 0) {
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
