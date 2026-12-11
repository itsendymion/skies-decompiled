typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipOrbitingFollowerTaskVec3 {
    f32 x;
    f32 y;
    f32 z;
} ShipOrbitingFollowerTaskVec3;

typedef struct ShipOrbitingFollowerTaskParams {
    u8 pad_00[0x2C];
    u32 orbit_2C;
    u32 lift_30;
    u32 pull_34;
} ShipOrbitingFollowerTaskParams;

typedef struct ShipOrbitingFollowerTaskSource {
    u8 pad_00[0x10];
    ShipOrbitingFollowerTaskParams *params_10;
} ShipOrbitingFollowerTaskSource;

typedef struct ShipOrbitingFollowerTaskShip {
    u8 pad_000[0x38];
    f32 position_38[3];
    u8 pad_044[4];
    s32 yaw_48;
    u8 pad_04C[0x78];
    s32 heading_C4;
} ShipOrbitingFollowerTaskShip;

typedef struct ShipOrbitingFollowerTaskRoute {
    u8 pad_000[0x38];
    ShipOrbitingFollowerTaskVec3 position_38;
    u8 pad_044[4];
    s32 yaw_48;
    u8 pad_04C[0xB4];
    void *model_100;
    u8 pad_104[0xC4];
    ShipOrbitingFollowerTaskSource *source_1C8;
    u8 pad_1CC[0x40];
    s32 angle_20C;
    u32 orbit_210;
    u32 lift_214;
    u8 pad_218[0x24];
    f32 anchor_23C[3];
    u8 pad_248[4];
    f32 drift_24C[3];
    f32 pull_258;
} ShipOrbitingFollowerTaskRoute;

typedef struct ShipOrbitingFollowerTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    ShipOrbitingFollowerTaskRoute *route_24;
} ShipOrbitingFollowerTaskTask;

extern ShipOrbitingFollowerTaskShip *player_actor;
extern s32 player_ship_placed;

extern void *memcpy(void *destination, const void *source, u32 size);
extern void texture_cache_register_list(void *model);
extern void texture_cache_release_list(void *model, s32 mode);
extern void actor_script_state_create(ShipOrbitingFollowerTaskTask *task);
extern s32 actor_poll_sync_record(ShipOrbitingFollowerTaskRoute *route);
extern s32 script_actor_step(ShipOrbitingFollowerTaskRoute *route);
extern void route_object_draw_with_textures(ShipOrbitingFollowerTaskRoute *route);
extern void actor_script_state_free(ShipOrbitingFollowerTaskRoute *route);
extern void route_task_release(ShipOrbitingFollowerTaskTask *task);
extern f32 angle_cosine_16bit(s32 angle);
extern f32 angle_sine_16bit(s32 angle);

void ship_orbiting_follower_task(ShipOrbitingFollowerTaskTask *task)
{
    ShipOrbitingFollowerTaskRoute *route;
    f32 anchor[3];
    f32 scaled[3];
    f32 orbit;
    f32 lift;
    s32 facing;
    s32 heading;
    s32 delta;
    s32 i;

    route = task->route_24;
    if (player_actor == 0) {
        return;
    }
    if (task->state_19 != 0xFF && player_ship_placed == 0) {
        return;
    }
    switch (task->state_19) {
    case 0:
        texture_cache_register_list(route->model_100);
        route->orbit_210 = route->source_1C8->params_10->orbit_2C;
        route->lift_214 = route->source_1C8->params_10->lift_30;
        route->pull_258 = (f32)route->source_1C8->params_10->pull_34 / 66.0f;
        memcpy(route->anchor_23C, player_actor->position_38, 0xC);
        actor_script_state_create(task);
        task->state_19++;
        /* fall through */
    case 1:
        if (actor_poll_sync_record(route) == 1) {
            task->state_19 = 2;
        }
        break;
    case 2:
        orbit = (f32)(s32)route->orbit_210 / 10.0f;
        lift = (f32)(s32)route->lift_214 / 10.0f;
        facing = 0xC000 - player_actor->yaw_48;
        heading = player_actor->heading_C4;
        memcpy(anchor, route->anchor_23C, 0xC);
        if (player_actor->position_38[0] > anchor[0] + 8400.0f) {
            anchor[0] += 16800.0f;
        } else if (player_actor->position_38[0] < anchor[0] - 8400.0f) {
            anchor[0] = anchor[0] - 16800.0f;
        }
        if (player_actor->position_38[2] > anchor[2] + 7200.0f) {
            anchor[2] += 14400.0f;
        } else if (player_actor->position_38[2] < anchor[2] - 7200.0f) {
            anchor[2] = anchor[2] - 14400.0f;
        }
        for (i = 0; i < 3; i++) {
            scaled[i] = route->pull_258 * (player_actor->position_38[i] - anchor[i]);
        }
        for (i = 0; i < 3; i++) {
            route->drift_24C[i] += (scaled[i] - route->drift_24C[i]) / 5.0f;
        }
        if (route->angle_20C > 0) {
            while (route->angle_20C >= 0x10000) {
                route->angle_20C -= 0x10000;
            }
        } else {
            while (route->angle_20C < 0) {
                route->angle_20C += 0x10000;
            }
        }
        if (heading > 0) {
            while (heading >= 0x10000) {
                heading -= 0x10000;
            }
        } else {
            while (heading < 0) {
                heading += 0x10000;
            }
        }
        if (heading > route->angle_20C) {
            delta = heading - route->angle_20C;
            if (delta > 0x8000) {
                route->angle_20C = route->angle_20C - (0x10000 - heading + route->angle_20C) / 5;
            } else {
                route->angle_20C = route->angle_20C + delta / 5;
            }
        } else {
            delta = heading - route->angle_20C;
            if (delta < -0x8000) {
                route->angle_20C = route->angle_20C + (heading + 0x10000 - route->angle_20C) / 5;
            } else {
                route->angle_20C = route->angle_20C + delta / 5;
            }
        }
        route->position_38.x = orbit * angle_cosine_16bit(facing - route->angle_20C) + player_actor->position_38[0] - route->drift_24C[0];
        route->position_38.y = player_actor->position_38[1] - lift - route->drift_24C[1];
        route->position_38.z = orbit * angle_sine_16bit(facing - route->angle_20C) + player_actor->position_38[2] - route->drift_24C[2];
        delta = player_actor->yaw_48 + player_actor->heading_C4 / 3;
        route->yaw_48 = delta - 0x4000;
        memcpy(route->anchor_23C, player_actor->position_38, 0xC);
        if (script_actor_step(route) == 0) {
            route_object_draw_with_textures(route);
            if (actor_poll_sync_record(route) == 2) {
                task->state_19 = 1;
            }
        }
        break;
    case 0xFF:
        if (route->model_100 != 0) {
            texture_cache_release_list(route->model_100, 0);
            route->model_100 = 0;
            actor_script_state_free(route);
            route_task_release(task);
        }
        break;
    }
}
