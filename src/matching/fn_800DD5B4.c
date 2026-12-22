typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f { f32 x, y, z; } Vec3f;
typedef struct Vec3i { s32 x, y, z; } Vec3i;

typedef struct Task {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    struct Route *route_24;
} Task;

typedef struct MotionParams {
    u8 pad_00[0x24];
    f32 finish_value_24;
    f32 effect_28;
    f32 effect_2C;
    u32 width_30;
    u32 height_34;
    u32 bit_index_38;
} MotionParams;

typedef struct Motion {
    u8 pad_00[4];
    s32 value_04;
    u8 pad_08[8];
    MotionParams *params_10;
} Motion;

typedef struct RenderObject {
    u8 pad_00[8];
    s32 value_08;
    u8 pad_0C[4];
    u16 kind_10;
    u16 id_12;
    s16 flags_14;
    u8 pad_16[2];
    Vec3f *position_18;
    u8 pad_1C[4];
    Vec3i *rotation_20;
} RenderObject;

typedef struct FlagObject {
    u8 pad_00[0x14];
    s16 flags_14;
} FlagObject;

typedef struct Route {
    u8 pad_000[8];
    s32 state_08;
    f32 speed_0C;
    f32 value_10;
    u8 pad_014[0x24];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
    s32 rx_44;
    s32 ry_48;
    s32 rz_4C;
    u8 pad_050[0x94];
    void *effect_E4;
    u8 pad_E8[0x18];
    void *resource_100;
    u8 pad_104[0x72];
    u16 flags_176;
    u8 pad_178[0x18];
    f32 finish_190;
    u8 pad_194[0x28];
    FlagObject *secondary_1BC;
    RenderObject *render_1C0;
    u8 pad_1C4[4];
    Motion *motion_1C8;
} Route;

typedef struct GlobalState {
    u8 pad_00[0x38];
    Vec3f position_38;
} GlobalState;

typedef struct FloatTemplate {
    f32 values[24];
} FloatTemplate;

extern const FloatTemplate discovery_box_corners;
extern u32 event_flag_bits[];
extern s32 discovery_box_inside_flags;
extern s32 player_ship_placed;
extern GlobalState *player_actor;
extern const f32 lbl_803495D0;
extern const f32 lbl_803495E4;
extern const f32 lbl_80349620;

extern void texcoord_scroll_tree(void *effect, s32 kind, s32 id);
extern void route_task_release(Task *task);
extern s32 script_actor_step(Route *route);
extern void script_handler_install(Route *route, s32 kind, void *callback);
extern void actor_script_state_free(Route *route);
extern void actor_script_state_create(Task *task);
extern s32 actor_poll_sync_record(Route *route);
extern void route_object_draw_with_textures(Route *route);
extern RenderObject *collision_list_new_box(f32 *values);
extern void collision_list_update_world(RenderObject *object);
extern void collision_sorted_node_remove(RenderObject *object);
extern void collision_sorted_node_insert(RenderObject *object);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void texture_cache_register_list(void *resource);
extern void object_take_entry_position(void);

extern void grid_cell_centre(const Vec3f *, Vec3f *);
extern void world_cell_centre_position(const Vec3i *, Vec3f *);
extern s32 grid_cell_steps(const Vec3f *, Vec3i *);
extern void clip_planes_push(void);
extern void clip_planes_pop(void);
extern void view_set_near_far(f32, f32);
extern void deferred_set_alpha_threshold(s32);
extern void deferred_reset_alpha_threshold(void);
extern f32 fog_near, fog_far, view_near;
extern const f32 lbl_803495C4, lbl_80349614, lbl_80349660;

void discovery_box_grid_task(Task *task)
{
    MotionParams *params;
    Vec3i coords;
    Vec3f point;
    Route *route;
    FloatTemplate shape;
    s32 is_set;
    u32 bit_index;

    route = task->route_24;
    params = route->motion_1C8->params_10;
    coords.x = *((u8 *)route + 0x16A);
    coords.y = 0;
    coords.z = *((u8 *)route + 0x16B);
    world_cell_centre_position(&coords, &point);
    if (player_actor != 0) {
        grid_cell_steps(&player_actor->position_38, &coords);
    } else {
        return;
    }
    if (**(s32 **)((u8 *)route + 0x260) != 0) {
        task->state_19 = 0xFF;
    } else {
        if (player_actor == 0) return;
        if (task->state_19 != 0xFF && player_ship_placed == 0) return;
    }
    clip_planes_push();
    fog_near = view_near;
    fog_far = lbl_803495D0;
    view_set_near_far(view_near, lbl_803495D0);

    switch (task->state_19) {
    case 0:
        *((s8 *)route + 0x1EC) = 1;
        shape = discovery_box_corners;
        shape.values[0] *= params->width_30;
        shape.values[1] *= params->height_34;
        shape.values[2] *= params->width_30;
        shape.values[3] *= params->width_30;
        shape.values[4] *= params->height_34;
        shape.values[5] *= params->width_30;
        shape.values[6] *= params->width_30;
        shape.values[7] *= params->height_34;
        shape.values[8] *= params->width_30;
        shape.values[9] *= params->width_30;
        shape.values[10] *= params->height_34;
        shape.values[11] *= params->width_30;
        shape.values[12] *= params->width_30;
        shape.values[13] *= params->height_34;
        shape.values[14] *= params->width_30;
        shape.values[15] *= params->width_30;
        shape.values[16] *= params->height_34;
        shape.values[17] *= params->width_30;
        shape.values[18] *= params->width_30;
        shape.values[19] *= params->height_34;
        shape.values[20] *= params->width_30;
        shape.values[21] *= params->width_30;
        shape.values[22] *= params->height_34;
        shape.values[23] *= params->width_30;

        route->render_1C0 = collision_list_new_box(shape.values);
        route->render_1C0->kind_10 = 0xC0;
        route->render_1C0->id_12 = 0x2E;
        route->render_1C0->value_08 = route->motion_1C8->value_04;
        route->render_1C0->position_18->x = route->x_38;
        route->render_1C0->position_18->y = route->y_3C;
        route->render_1C0->position_18->z = route->z_40;
        route->render_1C0->rotation_20->x = route->rx_44;
        route->render_1C0->rotation_20->y = route->ry_48;
        route->render_1C0->rotation_20->z = route->rz_4C;
        collision_list_update_world(route->render_1C0);
        if (route->resource_100 != 0) {
            texture_cache_register_list(route->resource_100);
        }
        route->speed_0C = lbl_80349620;
        route->value_10 = lbl_803495D0;
        route->state_08 = 1;
        *(s32 *)((u8 *)route + 0x2C) = 1;
        route->x_38 -= point.x;
        route->z_40 -= point.z;
        *(f32 *)((u8 *)route + 0x104) = route->x_38;
        *(f32 *)((u8 *)route + 0x108) = route->y_3C;
        *(f32 *)((u8 *)route + 0x10C) = route->z_40;
        actor_script_state_create(task);
        script_handler_install(route, 0xD, object_take_entry_position);
        route->flags_176 |= 0x1000;

        {
            s32 *values = (s32 *)route->motion_1C8->params_10;
            s32 value;
            if (values[0] > 3) value = values[4];
            else value = 0;
            if (value >= 0) *(f32 *)((u8 *)task + 0x20) = lbl_80349660;
        }
        bit_index = params->bit_index_38 + 0xB54;
        is_set = event_flag_bits[bit_index >> 5] &
                 (1U << (bit_index & 0x1F));
        is_set = (u32)(-is_set | is_set) >> 31;
        if (is_set) {
            goto bit_set;
        }
        collision_sorted_node_insert(route->render_1C0);
        if (route->secondary_1BC != 0) {
            route->secondary_1BC->flags_14 |= 0x8000;
        }
        route->finish_190 = lbl_803495E4;
        task->state_19 = 1;
        goto finished;

bit_set:
        task->state_19 = 2;
        goto finished;

    case 1:
        grid_cell_centre(&player_actor->position_38, &point);
        route->x_38 = *(f32 *)((u8 *)route + 0x104) + point.x - lbl_803495C4 * (f32)coords.x;
        route->y_3C = *(f32 *)((u8 *)route + 0x108);
        route->z_40 = *(f32 *)((u8 *)route + 0x10C) + point.z - lbl_803495C4 * (f32)coords.z;
        if (route->x_38 + params->width_30 > player_actor->position_38.x &&
            route->x_38 - params->width_30 < player_actor->position_38.x &&
            route->z_40 + params->width_30 > player_actor->position_38.z &&
            route->z_40 - params->width_30 < player_actor->position_38.z) {
            if (route->y_3C + params->height_34 > player_actor->position_38.y &&
                route->y_3C - params->height_34 < player_actor->position_38.y) {
                discovery_box_inside_flags |= 1;
            }
        }
        *(f32 *)((u8 *)route + 0x1C) = lbl_80349614;
        script_actor_step(route);
        *(f32 *)((u8 *)route + 0x1C) = lbl_803495E4;
        if (actor_poll_sync_record(route) == 1) {
            route->render_1C0->flags_14 |= 0x8000;
            if (route->secondary_1BC != 0) {
                route->secondary_1BC->flags_14 &= ~0x8000;
            }
            route->finish_190 = params->finish_value_24;
            task->state_19 = 2;
            goto finished;
        }
        break;

    case 2:
        grid_cell_centre(&player_actor->position_38, &point);
        route->x_38 = *(f32 *)((u8 *)route + 0x104) + point.x - lbl_803495C4 * (f32)coords.x;
        route->y_3C = *(f32 *)((u8 *)route + 0x108);
        route->z_40 = *(f32 *)((u8 *)route + 0x10C) + point.z - lbl_803495C4 * (f32)coords.z;
        actor_poll_sync_record(route);
        texcoord_scroll_tree(route->effect_E4, params->effect_28, params->effect_2C);
        deferred_set_alpha_threshold(0xC0);
        if (script_actor_step(route) == 0) {
            route_object_draw_with_textures(route);
        }
        deferred_reset_alpha_threshold();
        break;

    case 0xFF:
        if (*((s8 *)route + 0x1EC) != 0) {
        collision_sorted_node_remove(route->render_1C0);
        if (route->resource_100 != 0) {
            texture_cache_release_list(route->resource_100, 0);
        }
        actor_script_state_free(route);
        }
        route_task_release(task);
        break;
    }
finished:
    clip_planes_pop();
}
