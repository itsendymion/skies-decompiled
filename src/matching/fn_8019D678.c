typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;
typedef double f64;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct ShipWakeTrailTaskHeader {
    Vec3f *points_00;
    u32 *colors_04;
    void *extra_08;
    s32 count_0C;
} ShipWakeTrailTaskHeader;

typedef struct ShipWakeTrailTaskTrail {
    Vec3f points_000[0x30];
    u32 colors_240[0x30];
    u8 extra_300[0xC0];
    ShipWakeTrailTaskHeader header_3C0;
    f32 x_3D0[0x19];
    f32 x2_434[0x19];
    f32 z_498[0x19];
    f32 z2_4FC[0x19];
    f32 speed_560[0x19];
    f32 speed2_5C4[0x19];
    s32 index_628;
} ShipWakeTrailTaskTrail;

typedef struct ShipWakeTrailTaskInner {
    u8 pad_00[0x20];
    void *model_20;
} ShipWakeTrailTaskInner;

typedef struct ShipWakeTrailTaskRoute {
    u8 pad_000[0x1C8];
    ShipWakeTrailTaskInner *inner_1C8;
    u8 pad_1CC[0x90];
    ShipWakeTrailTaskTrail *trail_25C;
} ShipWakeTrailTaskRoute;

typedef struct ShipWakeTrailTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    ShipWakeTrailTaskRoute *route_24;
} ShipWakeTrailTaskTask;

typedef struct ShipWakeTrailTaskShip {
    u8 pad_00[0x38];
    Vec3f position_38;
    u8 pad_44[0x4];
    s32 angle_48;
    u8 pad_4C[0xB8];
    Vec3f target_104;
} ShipWakeTrailTaskShip;

extern ShipWakeTrailTaskShip *player_actor;
extern f32 ship_wake_speed;
extern const f32 ship_wake_trail_lead;
extern const f32 wake_trail_speed_scale;

extern void texture_cache_register_list(void *model);
extern void *arena_allocate_list0(u32 size);
extern f32 angle_sine_16bit(s32 angle);
extern f32 angle_cosine_16bit(s32 angle);
extern f32 math_signed_sqrt(double value);
extern void render_set_clamped_wrap(s32 value);
extern void render_set_mirrored_wrap(s32 value);
extern void render_texture_select_list(void *model);
extern void render_texture_bind_current_list(s32 value);
extern void ship_wake_trail_build(ShipWakeTrailTaskHeader *header, f32 *x, f32 *z, f32 *speed);
extern void texture_cache_release_list(void *model, s32 mode);
extern void arena_free_list0(void *resource);
extern void route_task_release(ShipWakeTrailTaskTask *task);

void ship_wake_trail_task(ShipWakeTrailTaskTask *task) {
    ShipWakeTrailTaskRoute *route;
    ShipWakeTrailTaskTrail *trail;
    f32 dx;
    f32 dz;
    f32 speed;
    f32 x;
    f32 z;
    f32 sine;
    f32 cosine;
    s32 stopped;
    s32 i;

    route = task->route_24;
    if (player_actor == 0) {
        return;
    }
    switch (task->state_19) {
    case 0:
        texture_cache_register_list(route->inner_1C8->model_20);
        trail = arena_allocate_list0(sizeof(ShipWakeTrailTaskTrail));
        route->trail_25C = trail;
        trail->header_3C0.points_00 = trail->points_000;
        trail->header_3C0.colors_04 = trail->colors_240;
        trail->header_3C0.extra_08 = trail->extra_300;
        trail->header_3C0.count_0C = 0x30;
        for (i = 0; i < 0x30; i++) {
            trail->header_3C0.points_00[i].y = (f32)(13.0 - 0.1 * (f64)i);
            trail->header_3C0.colors_04[i] = 0xFFFFFFFF;
        }
        trail->index_628 = 0x18;
        task->state_19++;
        /* fall through */
    case 1:
        sine = ship_wake_trail_lead * angle_sine_16bit(player_actor->angle_48);
        cosine = ship_wake_trail_lead * angle_cosine_16bit(player_actor->angle_48);
        dx = player_actor->position_38.x - player_actor->target_104.x;
        dz = player_actor->position_38.z - player_actor->target_104.z;
        if (ship_wake_speed > 1.0f) {
            stopped = 0;
        } else {
            stopped = 1;
        }
        ship_wake_speed = math_signed_sqrt(dx * dx + dz * dz);
        trail = route->trail_25C;
        if (ship_wake_speed > 1.0f) {
            if (trail->index_628 > 0) {
                trail->index_628--;
            } else {
                trail->index_628 = 0x18;
            }
            if (stopped != 0) {
                speed = 0.0f;
                trail->speed_560[trail->index_628] = speed;
                trail->speed2_5C4[trail->index_628] = speed;
            } else {
                speed = (ship_wake_speed - 1.0f) * wake_trail_speed_scale;
                trail->speed_560[trail->index_628] = speed;
                trail->speed2_5C4[trail->index_628] = speed;
            }
            x = player_actor->position_38.x + sine;
            trail->x_3D0[trail->index_628] = x;
            trail->x2_434[trail->index_628] = x;
            z = player_actor->position_38.z + cosine;
            trail->z_498[trail->index_628] = z;
            trail->z2_4FC[trail->index_628] = z;
        } else if (stopped == 0) {
            if (trail->index_628 > 0) {
                trail->index_628--;
            } else {
                trail->index_628 = 0x18;
            }
            speed = 0.0f;
            trail->speed_560[trail->index_628] = speed;
            trail->speed2_5C4[trail->index_628] = speed;
            x = player_actor->position_38.x + sine;
            trail->x_3D0[trail->index_628] = x;
            trail->x2_434[trail->index_628] = x;
            z = player_actor->position_38.z + cosine;
            trail->z_498[trail->index_628] = z;
            trail->z2_4FC[trail->index_628] = z;
        }
        render_set_clamped_wrap(0);
        render_set_mirrored_wrap(0);
        render_texture_select_list(route->inner_1C8->model_20);
        render_texture_bind_current_list(0);
        ship_wake_trail_build(&trail->header_3C0, &trail->x_3D0[trail->index_628], &trail->z_498[trail->index_628],
                    &trail->speed_560[trail->index_628]);
        break;
    case 0xFF:
        if (route->inner_1C8->model_20 != 0) {
            texture_cache_release_list(route->inner_1C8->model_20, 0);
        }
        arena_free_list0(route->trail_25C);
        route_task_release(task);
        break;
    }
}
