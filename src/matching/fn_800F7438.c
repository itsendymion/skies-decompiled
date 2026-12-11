typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct NpcWalkerChooseNextVector {
    f32 x_00;
    f32 y_04;
    f32 z_08;
} NpcWalkerChooseNextVector;

typedef struct NpcWalkerChooseNextRecord {
    u8 pad_00[0x2C];
    u32 range_2C;
    u8 pad_30[8];
    u32 word_38;
} NpcWalkerChooseNextRecord;

typedef struct NpcWalkerChooseNextController {
    u8 pad_00[0x10];
    NpcWalkerChooseNextRecord *record_10;
    u8 pad_14[8];
    u32 *list_1C;
    u8 pad_20[0x24];
    NpcWalkerChooseNextVector position_44;
} NpcWalkerChooseNextController;

typedef struct NpcWalkerChooseNextRoute {
    u8 pad_000[0x38];
    NpcWalkerChooseNextVector position_38;
    u8 pad_044[4];
    u32 word_48;
    u8 pad_04C[0x10];
    f32 f_5C;
    f32 f_60;
    f32 f_64;
    u8 pad_068[0x80];
    u32 current_E8;
    u8 pad_0EC[4];
    u32 target_F0;
    u8 pad_0F4[0x74];
    s16 state_168;
    u8 pad_16A[6];
    u16 kind_170;
    u8 pad_172[0x0E];
    s32 timer_180;
    u8 pad_184[8];
    f32 f_18C;
    f32 f_190;
    u8 pad_194[4];
    s32 word_198;
    s32 word_19C;
    f32 f_1A0;
    f32 f_1A4;
    u8 pad_1A8[0x20];
    NpcWalkerChooseNextController *controller_1C8;
    u8 pad_1CC[0x4C];
    u32 word_218;
    u8 kind_21C;
    u8 pad_21D[0x37];
    f32 f_254;
} NpcWalkerChooseNextRoute;

extern const f32 lbl_80349A28;
extern const f32 lbl_80349A38;
extern const f32 lbl_80349A50;
extern const f32 lbl_80349A5C;

extern s32 controller_table_nonempty(NpcWalkerChooseNextRoute *route);
extern s32 route_parameter_count_at_least(NpcWalkerChooseNextRoute *route, s32 id);
extern f32 points_distance(const NpcWalkerChooseNextVector *left, const NpcWalkerChooseNextVector *right);
extern u32 actor_record_motion_entry(NpcWalkerChooseNextRoute *route, u32 kind);
extern void route_object_clear_draw_state(NpcWalkerChooseNextRoute *route);
extern s32 game_rand(void);

static inline u8 fn_800F7438_current_kind(NpcWalkerChooseNextRoute *route)
{
    u8 kind;
    kind = 1;

    if (route != 0) {
        kind = route->kind_21C;
    }
    return kind;
}

static inline void fn_800F7438_restore(NpcWalkerChooseNextRoute *route)
{
    if (route != 0) {
        if (route->target_F0 == route->current_E8) {
            route->f_18C = route->f_1A0;
        } else if (route_parameter_count_at_least(route, 0xE) == 0 || route->controller_1C8->record_10->word_38 != 0) {
            route_object_clear_draw_state(route);
        }
    }
}

static inline void fn_800F7438_resume(NpcWalkerChooseNextRoute *route)
{
    u8 kind;

    kind = fn_800F7438_current_kind(route);
    if (route != 0) {
        if (kind != route->kind_170) {
            route->kind_170 = kind;
            route->f_18C = lbl_80349A28;
            route->f_1A4 = lbl_80349A28;
            route->word_198 = 0;
            route->word_19C = 0;
            route->current_E8 = actor_record_motion_entry(route, kind);
        }
        fn_800F7438_restore(route);
    }
}

static inline void fn_800F7438_stop(NpcWalkerChooseNextRoute *route)
{
    if (route != 0) {
        route->f_5C = lbl_80349A28;
        route->f_60 = lbl_80349A28;
        route->f_64 = lbl_80349A28;
        route->timer_180 = 0x5A;
    }
}

static inline void fn_800F7438_reset(NpcWalkerChooseNextRoute *route)
{
    if (route != 0) {
        fn_800F7438_resume(route);
        fn_800F7438_stop(route);
    }
}

static inline s32 fn_800F7438_in_range(NpcWalkerChooseNextRoute *route)
{
    struct RouteLimitQuery {
        s32 ready;
        s32 chase;
    } query;

    query.chase = 1;
    if (route != 0) {
        query.chase = 0;
        query.ready = 0;
        if (route_parameter_count_at_least(route, 0xE) != 0) {
            if (lbl_80349A28 != lbl_80349A5C * (f32)route->controller_1C8->record_10->range_2C) {
                query.ready = 1;
            }
        }
        if (query.ready != 0) {
            if (points_distance(&route->position_38, &route->controller_1C8->position_44) >=
                lbl_80349A5C * (f32)route->controller_1C8->record_10->range_2C) {
                query.chase = 1;
            }
        }
    }
    return query.chase;
}

static inline s32 fn_800F7438_random_pick(NpcWalkerChooseNextRoute *route)
{
    s32 hit;
    s32 any;
    s32 limit;
    s32 available;
    u8 i;
    s32 bound;

    hit = lbl_80349A50 * (f32)game_rand() < lbl_80349A38;
    if (hit) {
        any = 0;
        if (controller_table_nonempty(route) != 0) {
            available = (s32)route->controller_1C8->list_1C[0] - 0x2D;
            limit = available > 5 ? 5 : available;
            if (limit > 0) {
                bound = limit + 0x2C;
                i = 0x2D;
                any = 0;
                while (i <= bound) {
                    if (route->controller_1C8->list_1C[i + 1] != 0) {
                        any = 1;
                        break;
                    }
                    i++;
                }
            }
        }
        hit = any != 0;
    }
    return hit;
}

void npc_walker_choose_next(NpcWalkerChooseNextRoute *route)
{
    if (route == 0) {
        return;
    }
    switch (route->state_168) {
    case 0:
        break;
    case 0x15:
        route->state_168 = 0x15;
        break;
    case 8:
        route->f_190 = route->f_254;
    default:
        route->word_218 = route->word_48;
        if (fn_800F7438_in_range(route)) {
            fn_800F7438_reset(route);
            route->state_168 = 0xC;
        } else if (fn_800F7438_random_pick(route)) {
            fn_800F7438_reset(route);
            route->state_168 = 0x11;
        } else {
            fn_800F7438_reset(route);
            route->state_168 = 5;
        }
        break;
    }
}
