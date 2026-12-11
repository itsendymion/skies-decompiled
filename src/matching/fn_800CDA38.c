typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct LobbedProjectileTaskRoute LobbedProjectileTaskRoute;

typedef struct LobbedProjectileTaskState {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 pad_19[0x0B];
    LobbedProjectileTaskRoute *route_24;
} LobbedProjectileTaskState;

typedef struct LobbedProjectileTaskTask {
    u8 pad_00[0x08];
    LobbedProjectileTaskState *state_08;
    u8 pad_0C[0x0D];
    u8 status_19;
    u8 pad_1A[0x0A];
    LobbedProjectileTaskRoute *route_24;
} LobbedProjectileTaskTask;

typedef struct LobbedProjectileTaskSpec {
    u8 pad_00[0x2C];
    s32 speed_2C;
    s32 x_30;
    s32 y_34;
    s32 z_38;
} LobbedProjectileTaskSpec;

typedef struct LobbedProjectileTaskResource {
    u8 pad_00[0x10];
    LobbedProjectileTaskSpec *spec_10;
} LobbedProjectileTaskResource;

struct LobbedProjectileTaskRoute {
    u8 pad_000[0x38];
    f32 x_038;
    f32 y_03C;
    f32 z_040;
    s32 rotation_044[3];
    u8 pad_050[0x0C];
    f32 step_x_05C;
    f32 step_y_060;
    f32 step_z_064;
    u8 pad_068[0x64];
    f32 dest_x_0CC;
    f32 dest_y_0D0;
    f32 dest_z_0D4;
    u8 pad_0D8[0x2C];
    f32 target_x_104;
    f32 target_y_108;
    f32 target_z_10C;
    u8 pad_110[0x4C];
    f32 gravity_15C;
    u8 pad_160[0x0E];
    s16 field_16E;
    u8 pad_170[0x08];
    u16 id_178;
    u8 pad_17A[0x06];
    s32 ier_180;
    s32 done_184;
    u8 pad_188[0x40];
    LobbedProjectileTaskResource *resource_1C8;
    u8 pad_1CC[0x30];
    s16 count_1FC;
    s16 field_1FE;
    s16 index_200;
    s16 index_202;
    s16 field_204;
    s16 phase_206;
    u8 pad_208[4];
    s32 seed_20C;
};

extern const f32 lbl_803492A8;
extern const f32 lbl_803492AC;
extern const f32 lbl_803492B0;
extern const f32 lbl_803492C8;
extern const f32 lbl_803492D8;
extern const f32 lbl_803492DC;
extern const f32 lbl_803492E0;
extern const f32 lbl_803492EC;
extern const f32 lbl_803492F0;

extern void route_task_release_models(LobbedProjectileTaskTask *task);
extern void object_textures_register(LobbedProjectileTaskRoute *route);
extern void field_object_select_model(LobbedProjectileTaskRoute *route, s32 index);
extern void lobbed_fragment_task(LobbedProjectileTaskTask *task);
extern void lobbed_projectile_flame_task(LobbedProjectileTaskTask *task);
extern void lobbed_projectile_trail_task(LobbedProjectileTaskTask *task);
extern void lobbed_burst_part_task(LobbedProjectileTaskTask *task);
extern LobbedProjectileTaskTask *route_task_spawn_with_object(LobbedProjectileTaskTask *task, void (*callback)(LobbedProjectileTaskTask *), u16 id, LobbedProjectileTaskResource *resource);
extern void bound_sfx_start(s32 value_08, u8 value_0c, u8 value_0d, s8 value_18, void *field_2c, f32 value_1c, f32 value_20, f32 value_24, f32 value_28);
extern void angle_pitch_and_yaw_of_vector(s32 rotation[3], f32 *direction);
extern void route_object_draw_plain_wrapped(LobbedProjectileTaskRoute *route);
extern s32 game_rand(void);
extern f32 math_signed_sqrt(double value);

void lobbed_projectile_task(LobbedProjectileTaskTask *task)
{
    s32 i;
    LobbedProjectileTaskRoute *route;
    LobbedProjectileTaskRoute *source;
    LobbedProjectileTaskTask *child;
    LobbedProjectileTaskSpec *spec;
    s32 saved;
    f32 scale;

    route = task->route_24;
    if ((task->state_08->flags_18 & 0x40) == 0) {
        source = task->state_08->route_24;
    } else {
        source = 0;
        task->status_19 = 0xFF;
    }

    switch (task->status_19) {
    case 0:
    case 0xFE:
        field_object_select_model(route, 3);
        object_textures_register(route);
        spec = route->resource_1C8->spec_10;
        route->target_x_104 = lbl_803492A8 * (f32)spec->x_30;
        route->target_y_108 = lbl_803492A8 * (f32)spec->y_34;
        route->target_z_10C = lbl_803492A8 * (f32)spec->z_38;
        scale = lbl_803492A8 * (f32)spec->speed_2C;
        route->step_y_060 = math_signed_sqrt(lbl_803492AC * scale);
        scale = lbl_803492B0 * route->step_y_060;
        route->step_x_05C = (route->target_x_104 - route->x_038) / scale;
        route->step_z_064 = (route->target_z_10C - route->z_040) / scale;
        route->gravity_15C = lbl_803492E0;
        route->field_16E = 0;
        route_task_spawn_with_object(task, lobbed_projectile_trail_task, route->id_178, route->resource_1C8);
        for (i = 0; i < 3; i++) {
            child = route_task_spawn_with_object(task, lobbed_projectile_flame_task, route->id_178, route->resource_1C8);
            if (child != 0 && child->route_24 != 0) {
                child->route_24->index_202 = i;
            }
        }
        task->status_19 = 1;
        route->ier_180 = 2;
        break;
    case 1:
        if (source->done_184 == 0) {
            saved = route->rotation_044[2];
            angle_pitch_and_yaw_of_vector(route->rotation_044, &route->step_x_05C);
            route->rotation_044[2] = saved + 0x1000;
            route_object_draw_plain_wrapped(route);
            if (route->y_03C < route->target_y_108) {
                task->status_19 = 2;
                for (i = 0; i < 3; i++) {
                    child = route_task_spawn_with_object(task, lobbed_burst_part_task, route->id_178, route->resource_1C8);
                    if (child != 0 && child->route_24 != 0) {
                        child->route_24->x_038 = route->x_038;
                        child->route_24->y_03C = route->y_03C;
                        child->route_24->z_040 = route->z_040;
                        child->route_24->index_200 = i;
                        route->count_1FC++;
                        if (i == 0) {
                            bound_sfx_start(1, 5, 8, 0, child, lbl_803492DC, lbl_803492DC, lbl_803492DC, lbl_803492EC);
                        }
                    }
                }
            } else {
                route->ier_180--;
                if (route->ier_180 == 0) {
                    i = (s32)(lbl_803492F0 * (lbl_803492C8 * (f32)game_rand()));
                    i++;
                    do {
                        child = route_task_spawn_with_object(task, lobbed_fragment_task, route->id_178, route->resource_1C8);
                        if (child != 0 && child->route_24 != 0) {
                            child->route_24->phase_206 = route->phase_206;
                            child->route_24->seed_20C = (s32)(lbl_803492D8 * (lbl_803492C8 * (f32)game_rand()));
                            child->route_24->x_038 = route->x_038;
                            child->route_24->y_03C = route->y_03C;
                            child->route_24->z_040 = route->z_040;
                            child->route_24->dest_x_0CC = route->step_x_05C;
                            child->route_24->dest_y_0D0 = route->step_y_060;
                            child->route_24->dest_z_0D4 = route->step_z_064;
                            route->phase_206 = (route->phase_206 + 1) % 3;
                        }
                    } while (--i > 0);
                    route->ier_180 = 2;
                }
            }
        } else {
            task->status_19 = 4;
        }
        route->x_038 += route->step_x_05C;
        route->y_03C += route->step_y_060;
        route->z_040 += route->step_z_064;
        route->step_y_060 += route->gravity_15C;
        break;
    case 2:
        if (route->field_204 <= 0 && route->count_1FC <= 0) {
            task->status_19 = 4;
            route->done_184 = 1;
        }
        break;
    default:
        if (source != 0) {
            source->field_1FE--;
        }
        route_task_release_models(task);
        break;
    }
}
