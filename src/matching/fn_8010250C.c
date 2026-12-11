typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct FallingObjectTaskVec3f {
    f32 x;
    f32 y;
    f32 z;
} FallingObjectTaskVec3f;

typedef struct FallingObjectTaskVec3i {
    s32 x;
    s32 y;
    s32 z;
} FallingObjectTaskVec3i;

typedef struct FallingObjectTaskCollision {
    u8 pad_00[0x24];
    u16 flags_24;
} FallingObjectTaskCollision;

typedef struct FallingObjectTaskRoute {
    u8 pad_000[0x38];
    FallingObjectTaskVec3f position_038;
    FallingObjectTaskVec3i rotation_044;
    u8 pad_050[0x0C];
    FallingObjectTaskVec3f velocity_05C;
    FallingObjectTaskVec3i angular_velocity_068;
    u8 pad_074[0x8C];
    void *field_100;
    FallingObjectTaskVec3f target_104;
    u8 pad_110[0x70];
    s32 timer_180;
    u8 pad_184[0x34];
    FallingObjectTaskCollision *collision_1B8;
    void *resource_1BC;
    u8 pad_1C0[0x2C];
    s8 collision_state_1EC;
    u8 pad_1ED[0x63];
    f32 ground_offset_250;
    f32 vertical_speed_254;
    f32 vertical_acceleration_258;
} FallingObjectTaskRoute;

typedef struct FallingObjectTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    FallingObjectTaskRoute *route_24;
} FallingObjectTaskTask;

typedef struct FallingObjectTaskListener {
    u8 pad_00[0x10];
    FallingObjectTaskVec3f position_10;
    u8 pad_1C[0x20];
    f32 threshold_3C;
} FallingObjectTaskListener;

typedef struct FallingObjectTaskEventRecord {
    u8 pad_00[0x18];
    s16 counter_18;
    u8 pad_1A[0x42];
} FallingObjectTaskEventRecord;

typedef struct FallingObjectTaskEventTable {
    FallingObjectTaskEventRecord records[8];
    u8 pad_2E0[0x48];
    s8 indices_328[4];
} FallingObjectTaskEventTable;

extern const f32 lbl_80349B34;
extern const f32 lbl_80349B38;
extern const f32 lbl_80349B3C;
extern const f32 lbl_80349B40;
extern const f32 lbl_80349B44;
extern const f32 lbl_80349B48;
extern const f32 lbl_80349B4C;
extern const f32 lbl_80349B50;
extern const f32 lbl_80349B64;
extern FallingObjectTaskListener live_camera;
extern FallingObjectTaskEventTable game_progress;
extern FallingObjectTaskRoute *player_actor;

extern void *ground_probe_state_new(u32 mask0, u32 mask1, s32 kind);
extern s32 route_record100_active(FallingObjectTaskRoute *route);
extern void texture_cache_register_list(void *value);
extern s32 actor_poll_sync_record(FallingObjectTaskRoute *route);
extern void falling_object_setup(FallingObjectTaskRoute *route);
extern s32 ground_floor_position(FallingObjectTaskVec3f *position,
                       FallingObjectTaskCollision *collision);
extern s32 point_is_behind_direction_xz(FallingObjectTaskVec3f *position, FallingObjectTaskVec3f *target,
                       FallingObjectTaskVec3f *velocity);
extern void falling_object_bounce_velocity(FallingObjectTaskRoute *route, FallingObjectTaskVec3f *target,
                        FallingObjectTaskVec3f *velocity);
extern f32 points_distance(FallingObjectTaskVec3f *left, FallingObjectTaskVec3f *right);
extern f32 math_signed_sqrt(double value);
extern void fade_wave_primary_start_bounded(s32 channel, s32 kind, f32 value, f32 limit);
extern void sound_effect_play(s32 group, s32 kind, s32 enabled);
extern void storage_screen_send_script_payload(s32 group, s32 kind);
extern void collision_list_update_world(void *resource);
extern s32 collision_lists_touch(void *left, void *right);
extern void route_object_draw_plain_wrapped(FallingObjectTaskRoute *route);
extern void texture_cache_release_list(void *value, s32 mode);
extern void arena_free_list0(FallingObjectTaskCollision *collision);
extern void route_task_release(FallingObjectTaskTask *task);
extern double __fabs(double value);

static inline void reset_route_velocity(FallingObjectTaskRoute *route)
{
    f32 zero;

    if (&route->velocity_05C != 0) {
        zero = lbl_80349B34;
        route->velocity_05C.x = zero;
        route->velocity_05C.y = zero;
        route->velocity_05C.z = zero;
        if (route != 0) {
            route->velocity_05C.y = lbl_80349B50;
        }
    }
}

static inline void tick_route_timer(FallingObjectTaskRoute *route)
{
    s32 timer;

    timer = route->timer_180;
    if (timer > 0) {
        timer--;
    }
    route->timer_180 = timer;
}

static inline void update_collision_state(FallingObjectTaskRoute *route)
{
    if (route != 0) {
        switch (actor_poll_sync_record(route)) {
        case 1:
            route->collision_state_1EC = 0;
            break;
        case 2:
            route->collision_state_1EC = 1;
            break;
        }
    }
}

static inline void integrate_route_motion(FallingObjectTaskRoute *route)
{
    route->position_038.x += route->velocity_05C.x;
    route->position_038.y += route->velocity_05C.y;
    route->position_038.z += route->velocity_05C.z;
    route->rotation_044.x += route->angular_velocity_068.x;
    route->rotation_044.y += route->angular_velocity_068.y;
    route->rotation_044.z += route->angular_velocity_068.z;
}

static inline s32 probe_ground(FallingObjectTaskRoute *route, FallingObjectTaskVec3f *ground)
{
    FallingObjectTaskCollision *collision;
    s32 valid;

    valid = 0;
    if (ground != 0) {
        ground->x = lbl_80349B34;
        ground->y = lbl_80349B34;
        ground->z = lbl_80349B34;
        if (route != 0) {
            ground->x = route->position_038.x;
            ground->y = route->position_038.y;
            ground->z = route->position_038.z;
            collision = route->collision_1B8;
            if (ground != 0 && collision != 0 &&
                ground_floor_position(ground, collision) == 1 &&
                (collision->flags_24 & 0x2800) != 0x2800) {
                valid = 1;
            }
            ground->y += route->ground_offset_250;
        }
    }
    return valid;
}

static inline s32 is_partner_linked(FallingObjectTaskRoute *route)
{
    return route != 0 && player_actor != 0 &&
           collision_lists_touch(player_actor->resource_1BC, route->resource_1BC) != 0;
}

static inline void play_distance_effect(FallingObjectTaskRoute *route, f32 scale,
                                        f32 limit)
{
    f32 distance;

    if (route != 0) {
        distance = points_distance(&route->position_038,
                               &live_camera.position_10);
        if (distance > lbl_80349B3C) {
            scale /= math_signed_sqrt(distance);
        }
    }
    scale = (f32)__fabs(scale);
    fade_wave_primary_start_bounded(0, 2, scale > lbl_80349B40 ? lbl_80349B40 : scale, limit);
}

static inline void normalize_event_counters(void)
{
    s32 i;
    FallingObjectTaskEventRecord *record;

    for (i = 0; i < 4; i++) {
        s32 index;

        index = game_progress.indices_328[i];
        if (index >= 0) {
            record = &game_progress.records[index];
            if (record != 0) {
                if (record->counter_18 > 301) {
                    record->counter_18 -= 300;
                } else if (record->counter_18 > 1) {
                    record->counter_18 = 1;
                }
            }
        }
    }
}

static inline void update_partner_event(FallingObjectTaskRoute *route)
{
    collision_list_update_world(route->resource_1BC);
    if (route->timer_180 <= 0) {
        if (is_partner_linked(route) && route != 0) {
            play_distance_effect(route, lbl_80349B38, lbl_80349B44);
            normalize_event_counters();
            sound_effect_play(2, 5, 1);
            storage_screen_send_script_payload(0, 15);
            route->timer_180 = 60;
        }
    }
}

static inline void land_route(FallingObjectTaskRoute *route, f32 ground_y)
{
    if (route != 0) {
        route->position_038.y = ground_y;
        route->velocity_05C.y = route->vertical_speed_254;
        if (route->timer_180 <= 0 ||
            live_camera.threshold_3C <= lbl_80349B48) {
            play_distance_effect(route, lbl_80349B4C, lbl_80349B44);
        }
        sound_effect_play(1, 5, 0);
        storage_screen_send_script_payload(0, 1);
    }
}

static inline void advance_route(FallingObjectTaskRoute *route)
{
    tick_route_timer(route);
    update_collision_state(route);
    integrate_route_motion(route);
}

void falling_object_task(FallingObjectTaskTask *task)
{
    FallingObjectTaskRoute *route;

    if (task == 0 || (route = task->route_24) == 0) {
        return;
    }
    switch (task->state_19) {
    case 0:
        route->collision_1B8 = ground_probe_state_new(0xFFFF, 0xFFFF, 2);
        if (route->collision_1B8 == 0) {
            break;
        }
        if (route_record100_active(route) != 0) {
            texture_cache_register_list(route->field_100);
        }
        task->state_19 = 1;
        /* fall through */
    case 1:
        if (actor_poll_sync_record(route) == 1) {
            task->state_19 = 2;
        }
        break;
    case 2:
        falling_object_setup(route);
        reset_route_velocity(route);
        task->state_19 = 3;
        /* fall through */
    case 3:
    {
        FallingObjectTaskVec3f candidate;
        s32 valid;

        advance_route(route);

        valid = probe_ground(route, &candidate);

        if (valid == 0) {
            task->state_19 = 7;
        } else if (route->position_038.y <= candidate.y) {
            falling_object_bounce_velocity(route, &route->target_104, &route->velocity_05C);
            land_route(route, candidate.y);
            task->state_19 = 4;
        }

        update_partner_event(route);
        route_object_draw_plain_wrapped(route);
        break;
    }
    case 4:
    {
        FallingObjectTaskVec3f candidate;
        s32 valid;

        advance_route(route);
        route->velocity_05C.y -= route->vertical_acceleration_258;

        valid = probe_ground(route, &candidate);

        if (valid == 0 ||
            point_is_behind_direction_xz(&route->position_038, &route->target_104,
                         &route->velocity_05C) != 0) {
            task->state_19 = 5;
        } else if (route->position_038.y <= candidate.y) {
            land_route(route, candidate.y);
        }

        update_partner_event(route);
        route_object_draw_plain_wrapped(route);
        break;
    }
    case 5:
        if (route->timer_180 <= 0) {
            play_distance_effect(route, lbl_80349B4C, lbl_80349B64);
        }
        task->state_19 = 6;
        /* fall through */
    case 6:
    {
        s32 next_state;
        f32 upward;
        f32 zero;

        advance_route(route);
        route->velocity_05C.y -= route->vertical_acceleration_258;

        if (point_is_behind_direction_xz(&route->position_038, &route->target_104,
                         &route->velocity_05C) != 0) {
            upward = lbl_80349B50;
            zero = lbl_80349B34;
            route->velocity_05C.x = zero;
            route->velocity_05C.y = zero;
            route->velocity_05C.z = zero;
            route->velocity_05C.y = upward;
            route->vertical_acceleration_258 = zero;
        }
        if (route->position_038.y <= route->target_104.y) {
            next_state = 2;
            if (route->collision_state_1EC != 0) {
                next_state = 1;
            }
            task->state_19 = next_state;
        }

        update_partner_event(route);
        route_object_draw_plain_wrapped(route);
        break;
    }
    case 8:
    case 0xFF:
        if (route_record100_active(route) != 0) {
            texture_cache_release_list(route->field_100, 0);
        }
        arena_free_list0(route->collision_1B8);
        route->collision_1B8 = 0;
        route_task_release(task);
        break;
    case 7:
        route_object_draw_plain_wrapped(route);
        break;
    case 0xFE:
        break;
    }
}
