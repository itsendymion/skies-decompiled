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

typedef struct Route Route;

typedef struct Task {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    Route *route_24;
} Task;

typedef struct EffectData {
    u8 pad_00[0x24];
    f32 threshold_24;
    f32 scale_28;
} EffectData;

typedef struct EffectGroup {
    u8 pad_00[0x10];
    EffectData *data_10;
} EffectGroup;

typedef struct Gate {
    s32 value;
} Gate;

struct Route {
    u8 pad_00[0x08];
    s32 field_08;
    f32 field_0C;
    f32 field_10;
    u8 pad_14[0x10];
    void *handle_24;
    s32 field_28;
    s32 field_2C;
    u8 pad_30[0x08];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
    u8 pad_44[0xA0];
    void *handle_E4;
    u8 pad_E8[0x18];
    void *field_100;
    f32 base_x_104;
    f32 base_y_108;
    f32 base_z_10C;
    u8 pad_110[0x5A];
    u8 coord_x_16A;
    u8 coord_z_16B;
    u8 pad_16C[0x5C];
    EffectGroup *group_1C8;
    u8 pad_1CC[0x20];
    s8 active_1EC;
    u8 pad_1ED[0x1F];
    s32 field_20C;
    u8 pad_210[0x14];
    void *field_224;
    void *handle_228;
    u8 pad_22C[0x30];
    void *points_25C;
    Gate *gate_260;
    void *noise_264;
    void *copy_268;
};

typedef struct Global {
    u8 pad_00[0x38];
    Vec3f position;
} Global;

extern Global *player_actor;
extern f32 view_near;
extern f32 fog_near;
extern f32 fog_far;
extern const f32 lbl_803495C4;
extern const f64 lbl_803495C8;
extern const f32 lbl_803495D0;
extern const f32 lbl_803495E4;
extern const f32 lbl_80349620;
extern const f64 lbl_80349630;
extern const f32 lbl_80349638;

extern void grid_cell_centre(const Vec3f *, Vec3f *);
extern void world_cell_centre_position(const Vec3i *, Vec3f *);
extern void grid_cell_steps(const Vec3f *, Vec3i *);
extern void clip_planes_push(void);
extern void clip_planes_pop(void);
extern void view_set_near_far(f32, f32);
extern void texture_cache_register_list(void *);
extern void *model_chunk_skip_known_header(void *);
extern void model_tree_count_nodes(void *, s32 *);
extern void *arena_allocate_list0(s32);
extern void node_tree_write_positions(void *, f32 **);
extern s32 game_rand(void);
extern void *memcpy(void *, const void *, unsigned long);
extern void model_tree_set_positions(void *, void *);
extern void route_object_draw_with_textures(void *);
extern void arena_free_list0(void *);
extern void texture_cache_release_list(void *, s32);
extern void route_task_release(Task *);

#pragma fp_contract on
static inline f32 abs_value(f32 x)
{
    if (x < lbl_803495E4)
        x = -x;
    return x;
}

void shimmer_mesh_actor_task(Task *task)
{
    Route *route = task->route_24;
    Vec3i coords;
    Vec3f point;
    s32 i;
    f32 *cursor;
    f32 *copy_cursor;

    coords.x = route->coord_x_16A;
    coords.y = 0;
    coords.z = route->coord_z_16B;
    world_cell_centre_position(&coords, &point);
    if (player_actor != 0) {
        grid_cell_steps(&player_actor->position, &coords);
    } else {
        return;
    }

    if (route->gate_260->value != 0) {
        task->state_19 = 0xFF;
    } else if (player_actor == 0) {
        return;
    }

    clip_planes_push();
    fog_near = view_near;
    fog_far = lbl_803495D0;
    view_set_near_far(view_near, lbl_803495D0);

    switch (task->state_19) {
    case 0: {
        route->active_1EC = 1;
        if (route->field_100 != 0) {
            texture_cache_register_list(route->field_100);
        }
        route->field_0C = lbl_80349620;
        route->field_10 = lbl_803495D0;
        route->field_08 = 1;
        route->field_2C = 1;
        route->x_38 -= point.x;
        route->z_40 -= point.z;
        route->base_x_104 = route->x_38;
        route->base_y_108 = route->y_3C;
        route->base_z_10C = route->z_40;

        model_tree_count_nodes(model_chunk_skip_known_header(route->handle_E4), &route->field_20C);
        route->points_25C = arena_allocate_list0(route->field_20C * 12);
        route->noise_264 = arena_allocate_list0(route->field_20C * 12);
        route->copy_268 = arena_allocate_list0(route->field_20C * 12);
        cursor = (f32 *)route->points_25C;
        node_tree_write_positions(model_chunk_skip_known_header(route->handle_E4), &cursor);

        {
            f32 multiplier = 0.000030517578f;
            f64 offset = 0.5;

            for (i = 0; i < route->field_20C * 3; i++) {
                f32 value = (f32)game_rand();
                value = multiplier * value;
                ((f32 *)route->noise_264)[i] = value - offset;
            }
        }

        memcpy(route->copy_268, route->points_25C, (unsigned long)route->field_20C * 12);
        task->state_19 = 1;
        break;
    }

    case 1: {
        {
            f32 *noise;
            s32 i;
            f32 *points;
            EffectData *effect;
            f64 threshold;
            f32 zero;

            points = (f32 *)route->points_25C;
            noise = (f32 *)route->noise_264;
            copy_cursor = (f32 *)route->copy_268;
            effect = route->group_1C8->data_10;
            grid_cell_centre(&player_actor->position, &point);
            route->x_38 = route->base_x_104 + point.x - lbl_803495C4 * (f32)coords.x;
            route->y_3C = route->base_y_108;
            route->z_40 = route->base_z_10C + point.z - lbl_803495C4 * (f32)coords.z;
            zero = lbl_803495E4;
            threshold = lbl_80349630;

            for (i = 0; i < route->field_20C * 3; i++) {
                f32 delta = noise[i];
                f32 distance = delta < zero ? -delta : delta;

                if (distance < threshold ||
                    abs_value(copy_cursor[i] + noise[i] - points[i]) > effect->threshold_24) {
                    noise[i] = effect->scale_28 * (0.000030517578f * (f32)game_rand() - lbl_80349638);
                } else {
                    copy_cursor[i] += delta;
                }
            }
        }

        model_tree_set_positions(model_chunk_skip_known_header(route->handle_E4), &copy_cursor);
        route_object_draw_with_textures(route);
        break;
    }

    case 0xFF: {
        if (route->active_1EC != 0) {
            arena_free_list0(route->points_25C);
            arena_free_list0(route->noise_264);
            arena_free_list0(route->copy_268);
            if (route->field_100 != 0) {
                texture_cache_release_list(route->field_100, 0);
            }
        }
        route_task_release(task);
        break;
    }

    default:
        break;
    }

    clip_planes_pop();
}
