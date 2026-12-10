typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;
typedef struct RouteGroup RouteGroup;
typedef struct RouteClock RouteClock;
typedef struct RoutePath RoutePath;
typedef struct RouteMenuState RouteMenuState;
typedef struct RuntimeState RuntimeState;
typedef struct RouteOwner RouteOwner;

struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    RouteObject *route_24;
};

struct RouteClock {
    s32 frame_00;
    u8 pad_04[0x20];
    s32 value_24;
    u8 pad_28[0x0C];
    s32 value_34;
};

struct RouteGroup {
    u8 pad_00[0x10];
    RouteClock *clock_10;
};

struct RoutePath {
    u8 pad_00[4];
    s32 count_04;
};

struct RouteObject {
    u8 pad_000[0xE8];
    RoutePath *path_E8;
    u8 pad_EC[0xDC];
    RouteGroup *group_1C8;
    u8 pad_1CC[0x44];
    s32 field_210;
    u8 pad_214[0x38];
    f32 phase_offset_24C;
    f32 phase_step_250;
    f32 phase_254;
    f32 phase_period_258;
};

struct RouteMenuState {
    u8 pad_00[0x04];
    s32 route_id_04;
    signed char route_letter_08;
};

struct RuntimeState {
    u8 pad_00[0xE8];
    u32 flags_E8;
};

struct RouteOwner {
    u8 pad_000[0x1B8];
    void *handle_1B8;
};

extern RouteMenuState party_route;
extern RuntimeState event_flag_bits;
extern RouteOwner *player_actor;
extern const f32 lbl_8034943C;
extern const f32 lbl_80349450;

extern void actor_switch_motion(s32 target, RouteObject *route, f32 phase);
extern void path_follower_place_facing_ahead(RouteObject *route);
extern void route_task_release(RouteTask *task);

void path_follower_facing_task(RouteTask *task)
{
    RouteObject *route = task->route_24;

    switch (task->state_19) {
    case 0:
    case 0xFE: {
        s32 special = 0;

        if (party_route.route_id_04 == 0x6B) {
            if (party_route.route_letter_08 == 'd') {
                special = 1;
            }
        } else if (party_route.route_id_04 == 0xD1 &&
                   party_route.route_letter_08 == 'a') {
            special = 1;
        }
        if (special != 0) {
            task->state_19 = 2;
        } else {
            task->state_19 = 1;
        }
        break;
    }

    case 3:
        if (player_actor != 0 && player_actor->handle_1B8 != 0) {
            RouteClock *clock = route->group_1C8->clock_10;
            s32 value;
            f32 offset;

            value = clock->frame_00 > 8 ? clock->value_24 : 0;
            offset = (f32)value / lbl_80349450;
            route->phase_offset_24C = offset;
            actor_switch_motion(0, route, lbl_8034943C);
            value = clock->frame_00 > 0xC ? clock->value_34 : 0;
            if (lbl_8034943C > offset) {
                value = -value;
            }
            route->phase_step_250 = (f32)value / lbl_80349450;
            if (route->path_E8 != 0) {
                s32 count = route->path_E8->count_04 - 1;

                route->phase_period_258 = (f32)count;
                route->field_210 = count << 3;
            }
            path_follower_place_facing_ahead(route);
            task->state_19 = 4;
        }
        break;

    case 4:
        path_follower_place_facing_ahead(route);
        if ((event_flag_bits.flags_E8 & 1) != 0) {
            f32 zero = 0.0f;

            route->phase_254 = route->phase_254 + route->phase_offset_24C;
            if (zero <= route->phase_offset_24C) {
                if (route->phase_254 > (f32)route->field_210) {
                    route->phase_254 -= (f32)route->field_210;
                }
            } else if (route->phase_254 < zero) {
                route->phase_254 += (f32)route->field_210;
            }
        }
        break;

    case 1:
    case 2:
        break;

    default:
        route_task_release(task);
        break;
    }
}
