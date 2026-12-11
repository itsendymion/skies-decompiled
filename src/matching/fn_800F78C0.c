typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct StandingActorIdleLoopRecord {
    u8 pad_00[0x38];
    u32 word_38;
} StandingActorIdleLoopRecord;

typedef struct StandingActorIdleLoopList {
    s32 count_00;
    void *items_04[1];
} StandingActorIdleLoopList;

typedef struct StandingActorIdleLoopController {
    u8 pad_00[0x10];
    StandingActorIdleLoopRecord *record_10;
    u8 pad_14[8];
    StandingActorIdleLoopList *list_1C;
} StandingActorIdleLoopController;

typedef struct StandingActorIdleLoopRoute {
    u8 pad_000[0xE8];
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
    f32 f_1A8;
    u8 pad_1AC[0x1C];
    StandingActorIdleLoopController *controller_1C8;
    u8 pad_1CC[0x50];
    u8 kind_21C;
} StandingActorIdleLoopRoute;

extern const f32 lbl_80349A28;
extern const f32 lbl_80349A50;
extern const f32 lbl_80349A68;

extern s32 controller_table_nonempty(StandingActorIdleLoopRoute *route);
extern s32 route_parameter_count_at_least(StandingActorIdleLoopRoute *route, s32 id);
extern void actor_record_motion_restart(StandingActorIdleLoopRoute *route, u32 index);
extern f32 route_table_value_fraction_twin(StandingActorIdleLoopRoute *route, s32 id);
extern u32 actor_record_motion_entry(StandingActorIdleLoopRoute *route, u32 kind);
extern void route_object_clear_draw_state(StandingActorIdleLoopRoute *route);
extern void follower_place_beside_ship(StandingActorIdleLoopRoute *route);
extern void route_object_draw_with_textures(StandingActorIdleLoopRoute *route);
extern void route_object_draw_by_state(StandingActorIdleLoopRoute *route);
extern s32 game_rand(void);
extern s32 fn_8025A1A4(f32 value);

static inline u8 current_kind(StandingActorIdleLoopRoute *route)
{
    u8 kind = 1;

    if (route != 0) {
        kind = route->kind_21C;
    }
    return kind;
}

static inline s32 is_ready(StandingActorIdleLoopRoute *route)
{
    s32 ready = 0;

    if (route != 0 && controller_table_nonempty(route) != 0 && route_parameter_count_at_least(route, 0xE) != 0) {
        ready = 1;
    }
    return ready;
}

static inline void refresh(StandingActorIdleLoopRoute *route)
{
    if (route != 0) {
        if (route_parameter_count_at_least(route, 0xE) != 0 && route->controller_1C8->record_10->word_38 == 0) {
            if (route != 0) {
                follower_place_beside_ship(route);
                route_object_draw_with_textures(route);
            }
        } else {
            if (route != 0) {
                follower_place_beside_ship(route);
                route_object_draw_by_state(route);
            }
        }
    }
}

static inline void restore(StandingActorIdleLoopRoute *route)
{
    if (route != 0) {
        if (route->target_F0 == route->current_E8) {
            route->f_18C = route->f_1A0;
        } else if (route_parameter_count_at_least(route, 0xE) == 0 || route->controller_1C8->record_10->word_38 != 0) {
            route_object_clear_draw_state(route);
        }
    }
}

static inline void set_kind(StandingActorIdleLoopRoute *route, u8 kind)
{
    if (route != 0) {
        route->kind_170 = kind;
        actor_record_motion_restart(route, route->kind_170);
    }
}

static inline void resume(StandingActorIdleLoopRoute *route)
{
    u8 kind;

    kind = current_kind(route);
    if (route != 0) {
        if (kind != route->kind_170) {
            route->kind_170 = kind;
            route->f_18C = lbl_80349A28;
            route->f_1A4 = lbl_80349A28;
            route->word_198 = 0;
            route->word_19C = 0;
            route->current_E8 = actor_record_motion_entry(route, kind);
        }
        restore(route);
    }
}

void standing_actor_idle_loop(StandingActorIdleLoopRoute *route)
{
    u8 chosen;

    if (route == 0) {
        return;
    }
    switch (route->state_168) {
    case 0:
    case 1:
        switch (route->state_168) {
        case 0:
        default:
            if (is_ready(route)) {
                set_kind(route, current_kind(route));
                route->f_190 = route_table_value_fraction_twin(route, 0xC);
                route->f_1A8 = lbl_80349A68;
            }
            break;
        case 1:
            resume(route);
            break;
        }
        route->timer_180 = 0x5A;
        route->state_168 = 3;
    case 3:
        refresh(route);
        if (route->timer_180 > 0) {
            route->timer_180--;
        }
        if (route->timer_180 <= 0) {
            route->timer_180 = 0x5A;
            chosen = 0;
            if (controller_table_nonempty(route) != 0) {
                u8 candidates[8];
                u32 count = 0;

                if (controller_table_nonempty(route) != 0) {
                    s32 limit = route->controller_1C8->list_1C->count_00 - 0x28;
                    s32 available = limit > 5 ? 5 : limit;
                    if (available > 0) {
                        u8 *list;
                        StandingActorIdleLoopController *controller;
                        s32 last;
                        u8 index;

                        last = available + 0x27;
                        list = candidates;
                        for (index = 0x28, count = 0; index <= last; index++) {
                            controller = route->controller_1C8;
                            if (controller->list_1C->items_04[index] != 0) {
                                list[count++] = index;
                            }
                        }
                    }
                }
                if (count != 0) {
                    chosen = candidates[fn_8025A1A4((f32)count * (lbl_80349A50 * (f32)game_rand()))];
                }
            }
            if (chosen != 0) {
                route->kind_170 = chosen;
                route->word_198 = 0;
                route->state_168 = 4;
            }
        }
        break;
    case 4:
        refresh(route);
        if (route->word_198 != 0) {
            actor_record_motion_restart(route, route->kind_170);
            route->state_168 = 6;
        }
        break;
    case 5:
        route->f_18C = lbl_80349A28;
        restore(route);
        route->state_168 = 6;
    case 6:
        refresh(route);
        if (route->word_198 != 0) {
            route->state_168 = 0;
        }
        break;
    }
}
