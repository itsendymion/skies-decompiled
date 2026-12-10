typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef signed int s32;
typedef float f32;
typedef double f64;

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad_00[4];
    void *resource_04;
    void *object_08;
    Vec3 position_0C;
    s32 angle_18;
    s32 angle_1C;
    s32 angle_20;
    Vec3 size_24;
    Vec3 velocity_30;
    s32 spin_3C;
    s32 spin_40;
    s32 spin_44;
    f32 damping_48;
    f32 gravity_4C;
    s32 lifetime_50;
} EffectChild;

typedef struct Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    EffectChild *child_24;
} Task;

typedef struct {
    u8 pad_00[4];
    f32 chance_04;
    f32 size_08;
    f32 horizontal_scale_0C;
    f32 vertical_offset_10;
    f32 distance_scale_14;
    f32 speed_18;
    f32 gravity_1C;
    f32 spread_20;
    s32 spin_range_24;
    s32 lifetime_28;
    f32 minimum_distance_2C;
    f32 child_size_30;
    u8 pad_34[4];
    f32 height_offset_38;
    f32 height_range_3C;
    s32 type_40;
} EffectConfig;

typedef struct {
    u8 pad_00[0x10];
    EffectConfig *effect_10;
} RouteConfig;

typedef struct {
    u8 pad_00[0x1C8];
    RouteConfig *route_config_1C8;
    u8 pad_1CC[0x40];
    s32 sound_active_20C;
    s32 effect_active_210;
    u8 pad_214[0x28];
    s32 sound_handle_23C;
} Owner;

typedef struct {
    u8 pad_00[0xE4];
    void *object_E4;
    u8 pad_E8[0x18];
    void *resource_100;
} OwnerFields;

typedef struct {
    u8 pad_00[0x24];
    u16 flags_24;
} Collision;

typedef struct {
    u8 pad_00[0x38];
    Vec3 position_38;
    u8 pad_44[0xC0];
    f32 origin_x_104;
    u8 pad_108[4];
    f32 origin_z_10C;
    u8 pad_110[0xA8];
    Collision *collision_1B8;
} WorldObject;

extern WorldObject *player_actor;
static const f32 lbl_8034B5C8 = 3.0517578125e-05f;
static const f32 lbl_8034B5CC = 65536.0f;
static const f32 lbl_8034B5D0 = 0.5f;
static const f32 lbl_8034B5D4 = 0.0f;

extern void route_task_release(Task *task);
extern void *model_chunk_skip_known_header(void *object);
extern void sound_request_stop_by_id(s32 handle);
extern s32 sound_effect_play(s32 first, s32 second, s32 third);
extern s32 ground_floor_position(Vec3 *position, Collision *collision);
extern Task *task_create_payload_after_parent(Task *parent, void *callback, s32 size);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void texture_cache_register_list(void *resource);
extern s32 game_rand(void);
extern f32 math_signed_sqrt(f32 value);
extern void *memcpy(void *destination, const void *source, u32 length);
extern void field_spray_child(Task *task);

#pragma fp_contract on

void field_spray_task(Task *task)
{
    EffectConfig *config;
    Owner *owner = *(Owner **)((u8 *)task + 0x24);
    config = owner->route_config_1C8->effect_10;

    if (player_actor != 0) {
        switch (task->state_19) {
        case 0:
            texture_cache_register_list(((OwnerFields *)owner)->resource_100);
            task->state_19++;
            /* fall through */
        case 1: {
            f32 delta_x = player_actor->position_38.x - player_actor->origin_x_104;
            f32 delta_z = player_actor->position_38.z - player_actor->origin_z_10C;
            f32 distance = math_signed_sqrt(delta_x * delta_x + delta_z * delta_z);
            u16 collision_flags = player_actor->collision_1B8->flags_24;
            u8 collision_active = (u8)(collision_flags >> 8);
            u8 collision_type = (u8)((collision_flags >> 8) & 0x7F);

            if (collision_active != 0 && collision_type == config->type_40) {
                Vec3 position;
                memcpy(&position, &player_actor->position_38, sizeof(position));
                ground_floor_position(&position, player_actor->collision_1B8);
                if (!(player_actor->position_38.y < position.y) &&
                    !(player_actor->position_38.y > position.y + config->height_range_3C) &&
                    distance > config->minimum_distance_2C) {
                    owner->effect_active_210 = 1;
                    if (lbl_8034B5C8 * (f32)game_rand() > config->chance_04) {
                        Task *child_task = task_create_payload_after_parent(task, field_spray_child, 0x5C);
                        if (child_task != 0) {
                            f32 speed = config->speed_18 *
                                        (lbl_8034B5C8 * (f32)game_rand());
                            f32 turn = lbl_8034B5C8 * (f32)game_rand();
                            child_task->child_24 = (EffectChild *)((u8 *)child_task + 0x40);
                            child_task->child_24->resource_04 = ((OwnerFields *)owner)->resource_100;
                            child_task->child_24->object_08 =
                                model_chunk_skip_known_header(((OwnerFields *)owner)->object_E4);
                            child_task->child_24->position_0C.y = player_actor->position_38.y +
                                                   config->height_offset_38;
                            child_task->child_24->angle_18 = (s32)(lbl_8034B5CC *
                                                   (lbl_8034B5C8 * (f32)game_rand()));
                            child_task->child_24->angle_1C = (s32)(lbl_8034B5CC *
                                                   (lbl_8034B5C8 * (f32)game_rand()));
                            child_task->child_24->angle_20 = (s32)(lbl_8034B5CC *
                                                   (lbl_8034B5C8 * (f32)game_rand()));
                            child_task->child_24->size_24.x = config->child_size_30;
                            child_task->child_24->size_24.y = config->child_size_30;
                            child_task->child_24->size_24.z = config->child_size_30;
                            child_task->child_24->lifetime_50 = config->lifetime_28;
                            child_task->child_24->damping_48 = config->size_08;
                            child_task->child_24->gravity_4C = config->gravity_1C;
                            child_task->child_24->spin_3C = (s32)((f32)config->spin_range_24 *
                                                  (lbl_8034B5C8 * (f32)game_rand()));
                            child_task->child_24->spin_40 = (s32)((f32)config->spin_range_24 *
                                                  (lbl_8034B5C8 * (f32)game_rand()));
                            child_task->child_24->spin_44 = (s32)((f32)config->spin_range_24 *
                                                  (lbl_8034B5C8 * (f32)game_rand()));
                            {
                            if (lbl_8034B5C8 * (f32)game_rand() > lbl_8034B5D0) {
                                f32 base_position;
                                s32 cross_direction;
                                base_position = delta_x * speed + player_actor->position_38.x;
                                child_task->child_24->position_0C.x = config->spread_20 * (f32)(
                                    (delta_z > lbl_8034B5D4) - (delta_z < lbl_8034B5D4)) +
                                    base_position;
                                cross_direction = (delta_x > lbl_8034B5D4) -
                                                  (delta_x < lbl_8034B5D4);
                                base_position = delta_z * speed + player_actor->position_38.z;
                                child_task->child_24->position_0C.z = -((config->spread_20 * (f32)cross_direction) -
                                    base_position);
                                child_task->child_24->velocity_30.x = turn *
                                    (delta_z * config->horizontal_scale_0C) + delta_x;
                                child_task->child_24->velocity_30.y = distance * config->distance_scale_14 *
                                    (lbl_8034B5C8 * (f32)game_rand()) + config->vertical_offset_10;
                                child_task->child_24->velocity_30.z = -(turn *
                                    (delta_x * config->horizontal_scale_0C) - delta_z);
                            } else {
                                f32 base_position;
                                s32 cross_direction;
                                base_position = delta_x * speed + player_actor->position_38.x;
                                child_task->child_24->position_0C.x = -(config->spread_20 * (f32)(
                                    (delta_z > lbl_8034B5D4) - (delta_z < lbl_8034B5D4)) -
                                    base_position);
                                cross_direction = (delta_x > lbl_8034B5D4) -
                                                  (delta_x < lbl_8034B5D4);
                                base_position = delta_z * speed + player_actor->position_38.z;
                                child_task->child_24->position_0C.z = config->spread_20 * (f32)cross_direction +
                                    base_position;
                                child_task->child_24->velocity_30.x = -(turn *
                                    (delta_z * config->horizontal_scale_0C) - delta_x);
                                child_task->child_24->velocity_30.y = distance * config->distance_scale_14 *
                                    (lbl_8034B5C8 * (f32)game_rand()) + config->vertical_offset_10;
                                child_task->child_24->velocity_30.z = turn *
                                    (delta_x * config->horizontal_scale_0C) + delta_z;
                            }
                            }
                        }
                    }
                }
            }
        }
            break;
        case 0xFF:
            if (((OwnerFields *)owner)->resource_100 != 0) {
                texture_cache_release_list(((OwnerFields *)owner)->resource_100, 0);
            }
            if (owner->sound_active_20C != 0) {
                owner->sound_active_20C = 0;
                sound_request_stop_by_id(owner->sound_handle_23C);
            }
            route_task_release(task);
            return;
        }

        if (config->type_40 == 8) {
            if (owner->effect_active_210 != 0) {
                owner->effect_active_210 = 0;
                if (owner->sound_active_20C == 0) {
                    owner->sound_active_20C = 1;
                    owner->sound_handle_23C = sound_effect_play(8, 5, 8);
                    return;
                }
            } else if (owner->sound_active_20C != 0) {
                owner->sound_active_20C = 0;
                sound_request_stop_by_id(owner->sound_handle_23C);
            }
        }
    }
}

#pragma fp_contract reset
