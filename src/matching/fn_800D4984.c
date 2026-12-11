typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct SurfaceTrailSpawnerTaskVec {
    f32 x;
    f32 y;
    f32 z;
} SurfaceTrailSpawnerTaskVec;

typedef struct SurfaceTrailSpawnerTaskTexCoord {
    u16 s;
    u16 t;
} SurfaceTrailSpawnerTaskTexCoord;

typedef struct SurfaceTrailSpawnerTaskSurface {
    u8 pad_00[0x24];
    u16 flags_24;
} SurfaceTrailSpawnerTaskSurface;

typedef struct SurfaceTrailSpawnerTaskActor {
    u8 pad_00[0x38];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
    u8 pad_44[4];
    s32 angle_48;
    u8 pad_4C[0xB8];
    f32 prev_x_104;
    f32 prev_y_108;
    f32 prev_z_10C;
    u8 pad_110[4];
    s32 prev_angle_114;
    u8 pad_118[0xA0];
    SurfaceTrailSpawnerTaskSurface *surface_1B8;
} SurfaceTrailSpawnerTaskActor;

typedef struct SurfaceTrailSpawnerTaskParams {
    u8 pad_00[4];
    f32 chance_04;
    f32 spread_08;
    f32 height_spread_0C;
    f32 distance_10;
    f32 min_speed_14;
    f32 scale_x_18;
    f32 scale_y_1C;
    f32 speed_20;
    u8 pad_24[4];
    s32 fade_in_28;
    s32 fade_out_2C;
    s32 end_30;
    s32 alpha_34;
    s32 turn_38;
    s32 lift_3C;
    s32 max_count_40;
    s32 surface_kind_44;
    f32 max_y_48;
    f32 min_y_4C;
} SurfaceTrailSpawnerTaskParams;

typedef struct SurfaceTrailSpawnerTaskGroup {
    u8 pad_00[0x10];
    SurfaceTrailSpawnerTaskParams *params_10;
} SurfaceTrailSpawnerTaskGroup;

typedef struct SurfaceTrailSpawnerTaskOwner {
    u8 pad_00[0x100];
    void *resource_100;
    u8 pad_104[0xC4];
    SurfaceTrailSpawnerTaskGroup *group_1C8;
    u8 pad_1CC[0x40];
    s32 live_count_20C;
} SurfaceTrailSpawnerTaskOwner;

typedef struct SurfaceTrailSpawnerTaskPayload {
    u8 pad_00[4];
    void *resource_04;
    SurfaceTrailSpawnerTaskVec positions_08[4];
    u32 colors_38[4];
    SurfaceTrailSpawnerTaskTexCoord coords_48[4];
    SurfaceTrailSpawnerTaskVec *positions_58;
    u32 *colors_5C;
    SurfaceTrailSpawnerTaskTexCoord *coords_60;
    s32 count_64;
    f32 x_68;
    f32 y_6C;
    f32 z_70;
    s32 field_74;
    s32 field_78;
    s32 field_7C;
    f32 scale_x_80;
    f32 scale_y_84;
    f32 scale_z_88;
    f32 velocity_x_8C;
    f32 velocity_y_90;
    f32 velocity_z_94;
    s32 frame_98;
    s32 fade_in_9C;
    s32 fade_out_A0;
    s32 end_A4;
    s32 alpha_A8;
    s32 *counter_AC;
} SurfaceTrailSpawnerTaskPayload;

typedef struct SurfaceTrailSpawnerTaskChild {
    u8 pad_00[0x20];
    f32 value_20;
    SurfaceTrailSpawnerTaskPayload *payload_24;
    u8 pad_28[0x18];
    SurfaceTrailSpawnerTaskPayload payload_40;
} SurfaceTrailSpawnerTaskChild;

typedef struct SurfaceTrailSpawnerTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    SurfaceTrailSpawnerTaskOwner *owner_24;
} SurfaceTrailSpawnerTaskTask;

extern SurfaceTrailSpawnerTaskActor *player_actor;
extern s32 player_ship_placed;

extern u32 game_rand(void);
extern f32 angle_sine_16bit(s32 angle);
extern f32 angle_cosine_16bit(s32 angle);
extern f32 math_signed_sqrt(double value);
extern double fn_802629B0(double y, double x);
extern s32 texture_cache_register_list(void *resource);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void route_task_release(SurfaceTrailSpawnerTaskTask *task);
extern void footprint_quad_task(void *task);
extern SurfaceTrailSpawnerTaskChild *task_create_payload_after_parent(SurfaceTrailSpawnerTaskTask *parent, void (*callback)(void *), s32 size);

void surface_trail_spawner_task(SurfaceTrailSpawnerTaskTask *task)
{
    SurfaceTrailSpawnerTaskPayload *payload;
    SurfaceTrailSpawnerTaskChild *child;
    SurfaceTrailSpawnerTaskParams *params;
    SurfaceTrailSpawnerTaskOwner *owner;
    s32 angle;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 distance;
    f32 jitter_x;
    f32 jitter_z;
    f32 speed;
    f32 vx;
    f32 vz;
    u32 flags;
    u32 kind;

    owner = task->owner_24;
    params = owner->group_1C8->params_10;
    if (player_actor == 0) {
        return;
    }
    switch (task->state_19) {
    case 0:
        texture_cache_register_list(owner->resource_100);
        task->state_19++;
    case 1:
        dx = player_actor->x_38 - player_actor->prev_x_104;
        dy = player_actor->y_3C - player_actor->prev_y_108;
        dz = player_actor->z_40 - player_actor->prev_z_10C;
        if (player_ship_placed == 0) {
            return;
        }
        if (owner->live_count_20C >= params->max_count_40) {
            return;
        }
        if (params->surface_kind_44 != 200) {
            flags = player_actor->surface_1B8->flags_24;
            kind = (flags >> 8) & 0x7F;
            if ((u8)(flags >> 8) == 0) {
                return;
            }
            if ((s32)kind != params->surface_kind_44) {
                return;
            }
            if (player_actor->y_3C < params->min_y_4C || player_actor->y_3C > params->max_y_48) {
                return;
            }
            if (0.0f == dx && 0.0f == dz) {
                dx = angle_sine_16bit(player_actor->angle_48);
                dz = angle_cosine_16bit(player_actor->angle_48);
            }
        } else {
            flags = player_actor->surface_1B8->flags_24;
            kind = (flags >> 8) & 0x7F;
            if ((u8)(flags >> 8) != 0 && kind <= 7) {
                return;
            }
            if (math_signed_sqrt(dx * dx + dz * dz) <= params->min_speed_14) {
                return;
            }
        }
        if (!(1.0f / 32768.0f * (s32)game_rand() > params->chance_04)) {
            return;
        }
        child = task_create_payload_after_parent(task, footprint_quad_task, 0xB0);
        if (child == 0) {
            return;
        }
        angle = (s32)((u32)player_actor->angle_48 - (u32)player_actor->prev_angle_114);
        distance = params->distance_10 * (1.0f / 32768.0f * (s32)game_rand());
        game_rand();
        jitter_x = 1.0f / 32768.0f * (s32)game_rand() - 0.5;
        jitter_z = 1.0f / 32768.0f * (s32)game_rand() - 0.5;
        payload = child->payload_24 = &child->payload_40;
        payload->resource_04 = owner->resource_100;
        payload->y_6C = params->height_spread_0C * (1.0f / 32768.0f * (s32)game_rand() - 0.5f) + player_actor->y_3C +
                        dy * params->lift_3C;
        if (payload->y_6C > 130.0f) {
            payload->y_6C = 130.0f;
        }
        child->value_20 = -64.0f;
        payload->field_74 = 0;
        payload->field_78 = 0;
        payload->field_7C = 0;
        payload->scale_x_80 = params->scale_x_18;
        payload->scale_y_84 = params->scale_y_1C;
        payload->scale_z_88 = 1.0f;
        payload->alpha_A8 = params->alpha_34;
        payload->fade_in_9C = params->fade_in_28;
        payload->fade_out_A0 = params->fade_out_2C;
        payload->end_A4 = params->end_30;
        payload->positions_58 = payload->positions_08;
        payload->colors_5C = payload->colors_38;
        payload->coords_60 = payload->coords_48;
        payload->count_64 = 4;
        payload->positions_58[0].x = -1.0f;
        payload->positions_58[0].y = -1.0f;
        payload->positions_58[1].x = 1.0f;
        payload->positions_58[1].y = -1.0f;
        payload->positions_58[2].x = 1.0f;
        payload->positions_58[2].y = 1.0f;
        payload->positions_58[3].x = -1.0f;
        payload->positions_58[3].y = 1.0f;
        payload->coords_60[0].s = 0;
        payload->coords_60[0].t = 0;
        payload->coords_60[1].s = 0x100;
        payload->coords_60[1].t = 0;
        payload->coords_60[2].s = 0x100;
        payload->coords_60[2].t = 0x100;
        payload->coords_60[3].s = 0;
        payload->coords_60[3].t = 0x100;
        payload->positions_58[0].z = 0.0f;
        payload->colors_5C[0] = 0xFFFFFF;
        payload->positions_58[1].z = 0.0f;
        payload->colors_5C[1] = 0xFFFFFF;
        payload->positions_58[2].z = 0.0f;
        payload->colors_5C[2] = 0xFFFFFF;
        payload->positions_58[3].z = 0.0f;
        payload->colors_5C[3] = 0xFFFFFF;
        angle = (s32)((u32)angle * (u32)params->turn_38);
        angle = (s32)((u32)angle + (u32)(s32)(10430.381f * (f32)fn_802629B0(dz, dx)));
        speed = math_signed_sqrt(dx * dx + dz * dz);
        vx = speed * angle_cosine_16bit(angle);
        vz = speed * angle_sine_16bit(angle);
        payload->x_68 = jitter_x * params->spread_08 + (vx * distance + player_actor->x_38);
        payload->z_70 = jitter_z * params->spread_08 + (vz * distance + player_actor->z_40);
        payload->velocity_x_8C = (-vx * params->speed_20) / speed;
        payload->velocity_y_90 = 0.0f;
        payload->velocity_z_94 = (-vz * params->speed_20) / speed;
        owner->live_count_20C = (s32)((u32)owner->live_count_20C + 1);
        payload->counter_AC = &owner->live_count_20C;
        break;
    case 0xFF:
        if (owner->resource_100 != 0) {
            texture_cache_release_list(owner->resource_100, 0);
        }
        route_task_release(task);
        break;
    }
}
