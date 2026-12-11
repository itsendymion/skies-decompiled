typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteActorChooseMoveRetreatVec {
    f32 x;
    f32 y;
    f32 z;
} RouteActorChooseMoveRetreatVec;

typedef struct RouteActorChooseMoveRetreatAngles {
    s32 x;
    s32 y;
    s32 z;
} RouteActorChooseMoveRetreatAngles;

typedef struct RouteActorChooseMoveRetreatRouteTable {
    u32 count_00;
    void *routes_04[1];
} RouteActorChooseMoveRetreatRouteTable;

typedef struct RouteActorChooseMoveRetreatSettings {
    u8 pad_00[0x2C];
    u32 radius_2C;
} RouteActorChooseMoveRetreatSettings;

typedef struct RouteActorChooseMoveRetreatController {
    u8 pad_00[0x10];
    RouteActorChooseMoveRetreatSettings *settings_10;
    u8 pad_14[8];
    RouteActorChooseMoveRetreatRouteTable *table_1C;
    u8 pad_20[0x24];
    RouteActorChooseMoveRetreatVec target_44;
} RouteActorChooseMoveRetreatController;

typedef struct RouteActorChooseMoveRetreatOwner {
    u8 pad_000[0x38];
    RouteActorChooseMoveRetreatVec position_38;
    u8 pad_044[0x18];
    f32 velocity_x_5C;
    f32 velocity_y_60;
    f32 velocity_z_64;
    u8 pad_068[0x9C];
    RouteActorChooseMoveRetreatVec previous_104;
    u8 pad_110[0x54];
    f32 radius_164;
    s16 state_168;
    u8 pad_16A[6];
    u16 route_170;
    u8 pad_172[0x56];
    RouteActorChooseMoveRetreatController *controller_1C8;
    u8 pad_1CC[0x32];
    s16 wait_1FE;
    s16 timer_200;
    u8 pad_202[0x16];
    s32 heading_218;
    u8 pad_21C;
    u8 turn_21D;
} RouteActorChooseMoveRetreatOwner;

extern f32 points_distance(RouteActorChooseMoveRetreatVec *from, RouteActorChooseMoveRetreatVec *to);
extern s32 controller_table_nonempty(RouteActorChooseMoveRetreatOwner *owner);
extern s32 route_parameter_count_at_least(RouteActorChooseMoveRetreatOwner *owner, u32 threshold);
extern void record_rotation_between_points(RouteActorChooseMoveRetreatVec *from, RouteActorChooseMoveRetreatVec *to, RouteActorChooseMoveRetreatAngles *angles);
extern void actor_record_rotation_angles(RouteActorChooseMoveRetreatOwner *owner, RouteActorChooseMoveRetreatAngles *angles);
extern void actor_record_motion_restart(RouteActorChooseMoveRetreatOwner *owner, u16 route);
extern s32 game_rand(void);
extern s32 fn_8025A1A4(f32 value);
extern s32 route_actor_pick_open_direction(RouteActorChooseMoveRetreatOwner *owner, s32 sector, s32 mode);
extern s32 route_actor_pick_open_direction_adjacent(RouteActorChooseMoveRetreatOwner *owner, u8 sector);

static inline void fn_800F5C6C_collect_routes(RouteActorChooseMoveRetreatOwner *owner, u8 *routes, u32 *count)
{
    s32 limit;
    s32 available;
    u8 index;
    s32 last;
    RouteActorChooseMoveRetreatController *controller;
    u8 *cursor;
    u32 found;

    found = 0;
    if (controller_table_nonempty(owner) != 0) {
        available = owner->controller_1C8->table_1C->count_00 - 0x28;
        limit = available > 5 ? 5 : available;
        if (limit > 0) {
            last = limit + 0x27;
            cursor = routes;
            for (index = 0x28, found = 0; index <= last; index++) {
                controller = owner->controller_1C8;
                if (controller->table_1C->routes_04[index] != 0) {
                    cursor[found++] = index;
                }
            }
        }
    }
    *count = found;
}

static inline u8 fn_800F5C6C_random_route(RouteActorChooseMoveRetreatOwner *owner)
{
    u8 routes[8];
    u32 count;
    u8 route;

    route = 0;
    if (controller_table_nonempty(owner) != 0) {
        fn_800F5C6C_collect_routes(owner, routes, &count);
        if (count != 0) {
            route = routes[fn_8025A1A4((f32)count * (1.0f / 32768.0f * game_rand()))];
        }
    }
    return route;
}

static inline void fn_800F5C6C_store_route(RouteActorChooseMoveRetreatOwner *owner, u16 route)
{
    if (owner != 0) {
        owner->route_170 = route;
        actor_record_motion_restart(owner, owner->route_170);
    }
}

static inline void fn_800F5C6C_set_route(RouteActorChooseMoveRetreatOwner *owner, s32 route)
{
    if (owner != 0 && route != owner->route_170) {
        fn_800F5C6C_store_route(owner, route);
    }
}

static inline void fn_800F5C6C_restart(RouteActorChooseMoveRetreatOwner *owner, u16 route)
{
    if (owner != 0) {
        owner->velocity_x_5C = 0.0f;
        owner->velocity_y_60 = 0.0f;
        owner->velocity_z_64 = 0.0f;
        owner->previous_104.x = owner->position_38.x;
        owner->previous_104.y = owner->position_38.y;
        owner->previous_104.z = owner->position_38.z;
        fn_800F5C6C_set_route(owner, route);
    }
}

static inline s32 fn_800F5C6C_outside(RouteActorChooseMoveRetreatOwner *owner)
{
    struct RouteLimitQuery {
        s32 ready;
        s32 chase;
    } query;

    query.chase = 1;
    if (owner != 0) {
        query.chase = 0;
        query.ready = 0;
        if (route_parameter_count_at_least(owner, 14) != 0) {
            if (0.0f != 4.0f * (f32)owner->controller_1C8->settings_10->radius_2C) {
                query.ready = 1;
            }
        }
        if (query.ready != 0) {
            if (points_distance(&owner->position_38, &owner->controller_1C8->target_44) >=
                4.0f * (f32)owner->controller_1C8->settings_10->radius_2C) {
                query.chase = 1;
            }
        }
    }
    return query.chase;
}

static inline u8 fn_800F5C6C_sector(RouteActorChooseMoveRetreatOwner *owner, s32 angle)
{
    RouteActorChooseMoveRetreatAngles angles;
    s32 sector;
    u8 result;

    result = 0;
    if (owner != 0) {
        actor_record_rotation_angles(owner, &angles);
        sector = (s8)(((angle - angles.y + 0x1000) / 0x2000) % 8);
        if (sector < 0) {
            sector += 8;
        }
        result = sector;
    }
    return result;
}

static inline void fn_800F5C6C_direction(RouteActorChooseMoveRetreatOwner *owner, RouteActorChooseMoveRetreatController *controller,
                                         RouteActorChooseMoveRetreatAngles *angles)
{
    if (owner != 0 && controller != 0 && angles != 0) {
        record_rotation_between_points(&owner->position_38, &controller->target_44, angles);
    }
}

static inline u8 fn_800F5C6C_target_sector(RouteActorChooseMoveRetreatOwner *owner, RouteActorChooseMoveRetreatController *controller)
{
    RouteActorChooseMoveRetreatAngles angles;
    s32 angle;
    u8 result;

    result = 0;
    if (owner != 0) {
        fn_800F5C6C_direction(owner, controller, &angles);
        angle = angles.y;
        result = fn_800F5C6C_sector(owner, angle);
    }
    return result;
}

static inline s32 fn_800F5C6C_sector_angle(RouteActorChooseMoveRetreatOwner *owner, u8 sector)
{
    RouteActorChooseMoveRetreatAngles angles;
    s32 result;

    result = 0;
    if (owner != 0) {
        actor_record_rotation_angles(owner, &angles);
        result = angles.y + (sector << 13);
        result %= 0x10000;
    }
    return result;
}

static inline u16 fn_800F5C6C_turn(RouteActorChooseMoveRetreatOwner *owner, s32 choice, u8 mode)
{
    struct TurnState {
        u16 state;
        u8 sector;
    } turn;

    turn.state = 0x15;
    if (owner != 0) {
        turn.sector = choice;
        if (turn.sector == 8) {
            turn.state = mode + 2;
        } else if (owner->heading_218 != fn_800F5C6C_sector_angle(owner, turn.sector)) {
            owner->heading_218 = fn_800F5C6C_sector_angle(owner, turn.sector);
            owner->turn_21D = mode;
            turn.state = 7;
        } else {
            turn.state = mode;
        }
    }
    return turn.state;
}

static inline s32 fn_800F5C6C_chase_target(RouteActorChooseMoveRetreatOwner *owner)
{
    s32 result;

    result = 8;
    if (owner != 0 && owner->controller_1C8 != 0) {
        result = route_actor_pick_open_direction(owner, fn_800F5C6C_target_sector(owner, owner->controller_1C8), 1);
    }
    return result;
}

static inline s32 fn_800F5C6C_retreat_target(RouteActorChooseMoveRetreatOwner *owner)
{
    extern s32 route_actor_pick_open_direction_adjacent();
    s32 result;

    result = 8;
    if (owner != 0 && owner->controller_1C8 != 0) {
        result = route_actor_pick_open_direction_adjacent(owner, fn_800F5C6C_target_sector(owner, owner->controller_1C8));
    }
    return result;
}

static inline s32 fn_800F5C6C_has_extra_route(RouteActorChooseMoveRetreatOwner *owner)
{
    s32 found;
    s32 limit;
    s32 available;
    u8 index;
    s32 last;

    found = 0;
    if (controller_table_nonempty(owner) != 0) {
        available = owner->controller_1C8->table_1C->count_00 - 0x2D;
        limit = available > 5 ? 5 : available;
        if (limit > 0) {
            last = limit + 0x2C;
            for (index = 0x2D, found = 0; index <= last; index++) {
                if (owner->controller_1C8->table_1C->routes_04[index] != 0) {
                    found = 1;
                    break;
                }
            }
        }
    }
    return found;
}

static inline s32 fn_800F5C6C_retreat_roll(RouteActorChooseMoveRetreatOwner *owner)
{
    return 1.0f / 32768.0f * game_rand() < 0.5f && fn_800F5C6C_has_extra_route(owner) != 0;
}

static inline u8 fn_800F5C6C_wander(RouteActorChooseMoveRetreatOwner *owner)
{
    u8 route;

    route = 0;
    if (1.0f / 32768.0f * game_rand() < 0.5f) {
        route = fn_800F5C6C_random_route(owner);
    }
    return route;
}

u16 route_actor_choose_move_retreat(RouteActorChooseMoveRetreatOwner *owner, s32 force)
{
    f32 distance;
    u8 route;
    s32 chase;
    s32 extra;
    u16 result;

    result = 0x15;
    if (owner != 0) {
        distance = points_distance(&owner->position_38, &owner->previous_104);
        if (owner->wait_1FE <= 0) {
            route = fn_800F5C6C_wander(owner);
            if (route != 0) {
                fn_800F5C6C_restart(owner, route);
                return 6;
            }
        }
        if (distance >= 4.0f) {
            chase = fn_800F5C6C_outside(owner);
            if (chase != 0) {
                result = fn_800F5C6C_turn(owner, fn_800F5C6C_chase_target(owner), 9);
                return result;
            }
        }
        if (owner->timer_200 <= 0) {
            extra = fn_800F5C6C_retreat_roll(owner);
            if (extra != 0) {
                owner->timer_200 = 300;
                result = fn_800F5C6C_turn(owner, fn_800F5C6C_retreat_target(owner), 0xE);
                return result;
            }
        }
        if (force != 0 || distance >= 16.0f) {
            result = fn_800F5C6C_turn(owner, route_actor_pick_open_direction_adjacent(owner, fn_800F5C6C_sector(owner, owner->heading_218)), 2);
            return result;
        }
        result = owner->state_168;
    }
    return result;
}
