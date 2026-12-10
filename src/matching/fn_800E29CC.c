typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct TypeData {
    s32 type;
    u8 pad_04[0x34];
    s32 value_38;
} TypeData;

typedef struct Container {
    u8 pad_00[0x10];
    TypeData *type_data;
    u8 pad_14[0x0C];
    void *resource;
} Container;

typedef struct Route {
    u8 pad_000[0x38];
    f32 value_38;
    f32 value_3C;
    f32 value_40;
    u8 pad_044[0x184];
    Container *container;
    u8 pad_1CC[0x40];
    s32 count_20C;
    s32 index_210;
    u8 pad_214[0x38];
    f32 value_24C;
    f32 value_250;
    u8 pad_254[8];
    Vec3 *points_25C;
} Route;

typedef struct State {
    u8 pad_00[0x19];
    u8 status_19;
    u8 pad_1A[0x0A];
    Route *route_24;
} State;

typedef struct VecTable {
    u8 pad_00[0x38];
    Vec3 points[3];
} VecTable;

typedef struct ExternalObject {
    u8 pad_00[0x24];
    void *value_24;
} ExternalObject;

typedef struct RuntimeState {
    u8 pad_00[0x88];
    u32 flags_88;
} RuntimeState;

typedef struct Controller {
    u8 pad_00[8];
    u32 flags_08;
} Controller;

extern VecTable *player_actor;
extern ExternalObject *minimap_active_task;
extern RuntimeState event_flag_bits;
extern Controller *pad_record_table[];
extern const f32 lbl_8034970C;
extern const f32 lbl_80349734;
extern const f32 lbl_80349728;
extern const f32 lbl_80349738;
extern const f32 lbl_80349730;

extern void texture_cache_register_list(void *resource);
extern void *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern s32 message_window_is_showing(void);
extern f32 player_variant_camera_value(void);
extern s32 player_action_class(void);
extern void route_object_draw_with_textures(Route *route);
/* Caller-side order: retail evaluates the floats before the state argument. */
extern void minimap_point_from_world(s32 mode, f32 x, f32 y, f32 z, void *state, f32 *out_x, f32 *out_y);
extern u32 fn_8025A1A4(f32 value);
extern void screen_rect_draw_flat(u32 color, s16 a, s16 b, s16 c, s16 d, f32 value);
extern void arena_free_list0_clone(void *resource);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void route_task_release(State *state);

void map_trail_task(State *state)
{
    Route *route = state->route_24;
    f32 time;
    f32 scale;
    f32 base;
    f32 value1;
    f32 value2;
    s32 i;
    Vec3 *points;

    switch (state->status_19) {
    case 0:
    case 0xFE:
        if (route->container->resource != 0) {
            texture_cache_register_list(route->container->resource);
        }
        route->count_20C = 0;
        route->index_210 = 0;
        route->points_25C = arena_allocate_counted_flagged_list0(1, 0x24);
        route->value_24C = lbl_8034970C;
        route->value_250 = lbl_80349734;
        state->status_19 = 1;
        /* fall through */

    case 1:
        if (player_actor == 0 || minimap_active_task == 0 ||
            (event_flag_bits.flags_88 & 0x40) != 0 || message_window_is_showing() == 1) {
            return;
        }
        points = route->points_25C;
        time = player_variant_camera_value();
        if ((pad_record_table[0]->flags_08 & 0x200) != 0 &&
            player_action_class() == 0) {
            points[route->index_210].x = player_actor->points[0].x;
            points[route->index_210].y = player_actor->points[0].y;
            points[route->index_210].z = player_actor->points[0].z;
            if (++route->index_210 >= 3) {
                route->index_210 = 0;
            }
            if (++route->count_20C > 3) {
                route->count_20C = 3;
            }
        }

        base = lbl_80349728;
        scale = lbl_80349738;
        for (i = 0; i < route->count_20C; points++, i++) {
            route->value_38 = points->x;
            route->value_3C = base + (time + points->y);
            route->value_40 = points->z;
            route_object_draw_with_textures(route);
            {
                TypeData *type_data = route->container->type_data;
                s32 value = type_data->type > 13 ? type_data->value_38 : 0;
                minimap_point_from_world(value, route->value_38, route->value_3C, route->value_40,
                            minimap_active_task->value_24, &value2, &value1);
            }
            {
                u32 color = fn_8025A1A4(scale * route->value_24C);

                screen_rect_draw_flat((color << 24) | 0x00FFFFFF,
                            (s16)(value2 - base), (s16)(value1 - base),
                            (s16)(base + value2), (s16)(base + value1),
                            lbl_80349730);
            }
        }

        route->value_24C = route->value_24C + route->value_250;
        if (route->value_24C < 0.3f) {
            route->value_24C = 0.3f;
            route->value_250 = -route->value_250;
        } else if (route->value_24C > lbl_8034970C) {
            route->value_24C = lbl_8034970C;
            route->value_250 = -route->value_250;
        }
        break;

    case 0xFF:
        arena_free_list0_clone(route->points_25C);
        if (route->container->resource != 0) {
            texture_cache_release_list(route->container->resource, 0);
        }
        route_task_release(state);
        break;
    default:
        break;
    }
}
