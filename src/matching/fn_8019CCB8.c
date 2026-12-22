typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct PlayerWakeSpritesVec3 {
    f32 x;
    f32 y;
    f32 z;
} PlayerWakeSpritesVec3;

typedef struct PlayerWakeSpritesSpec {
    f32 chance_00;
    f32 distance_04;
    f32 band_08;
    s32 kind_0C;
    s32 turn_10;
    s32 life_14;
    f32 speed_18;
    f32 spread_1C;
    f32 stretch_20;
    f32 scale_x_24;
    f32 scale_y_28;
    f32 fade_2C;
} PlayerWakeSpritesSpec;

typedef struct PlayerWakeSpritesParameters {
    u32 option_count_00;
    PlayerWakeSpritesSpec spec_04;
} PlayerWakeSpritesParameters;

typedef struct PlayerWakeSpritesController {
    u8 pad_00[0x10];
    PlayerWakeSpritesParameters *parameters_10;
} PlayerWakeSpritesController;

typedef struct PlayerWakeSpritesRoute {
    u8 pad_00[0xE4];
    void *model_E4;
    u8 pad_E8[0x18];
    void *resource_100;
    u8 pad_104[0xC4];
    PlayerWakeSpritesController *controller_1C8;
    u8 pad_1CC[0x40];
    s32 sound_20C;
    u8 pad_210[0x2C];
    u32 handle_23C;
} PlayerWakeSpritesRoute;

typedef struct PlayerWakeSpritesCollision {
    u8 pad_00[0x24];
    u16 flags_24;
} PlayerWakeSpritesCollision;

typedef struct PlayerWakeSpritesEntity {
    u8 pad_00[0x38];
    PlayerWakeSpritesVec3 position_38;
    u8 pad_44[4];
    s32 angle_48;
    u8 pad_4C[0xB8];
    PlayerWakeSpritesVec3 target_104;
    u8 pad_110[0xA8];
    PlayerWakeSpritesCollision *collision_1B8;
} PlayerWakeSpritesEntity;

typedef struct PlayerWakeSpritesEffect {
    void *resource_00;
    void *model_04;
    f32 x_08;
    f32 y_0C;
    f32 z_10;
    u8 pad_14[4];
    s32 angle_18;
    u8 pad_1C[0x10];
    f32 velocity_x_2C;
    u8 pad_30[4];
    f32 velocity_z_34;
    f32 stretch_38;
    f32 fade_3C;
    s32 turn_40;
    u8 pad_44[4];
    s32 life_48;
    s32 *sound_4C;
    s32 side_50;
} PlayerWakeSpritesEffect;

typedef struct PlayerWakeSpritesTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[6];
    f32 depth_20;
    void *record_24;
    u8 pad_28[0x18];
    PlayerWakeSpritesEffect effect_40;
} PlayerWakeSpritesTask;

extern PlayerWakeSpritesEntity *player_actor;
extern const f32 lbl_8034B5E0;
extern const f32 lbl_8034B5E4;
extern const f32 lbl_8034B5E8;
extern const char player_wake_sprites_message[];

extern void texture_cache_register_list(void *resource);
extern void debug_print_compiled_out(const char *format, ...);
extern f32 math_signed_sqrt(f32 value);
extern s32 game_rand(void);
extern void *memcpy(void *destination, const void *source, u32 size);
extern s32 ground_floor_position(PlayerWakeSpritesVec3 *position, PlayerWakeSpritesCollision *collision);
extern PlayerWakeSpritesTask *task_create_payload_after_parent(PlayerWakeSpritesTask *parent, void *callback, s32 payload_size);
extern void swinging_sprite_step(void);
extern f32 angle_cosine_16bit(s32 angle);
extern f32 angle_sine_16bit(s32 angle);
extern void *model_chunk_skip_known_header(void *model);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void sound_request_stop_by_id(s32 handle);
extern void route_task_release(PlayerWakeSpritesTask *task);
extern s32 sound_effect_play(s32 first, s32 second, s32 third);

void player_wake_sprites(PlayerWakeSpritesTask *task)
{
    PlayerWakeSpritesSpec *spec;
    PlayerWakeSpritesRoute *route = task->record_24;
    PlayerWakeSpritesTask *child;
    PlayerWakeSpritesEffect *effect;
    PlayerWakeSpritesVec3 position;
    f32 distance;
    f32 dx;
    f32 dy;
    f32 base_x;
    f32 base_y;
    f32 scale_x;
    f32 scale_y;
    u32 flags;
    s32 kind;

    spec = &route->controller_1C8->parameters_10->spec_04;
    if (player_actor == 0) {
        return;
    }
    switch (task->state_19) {
    case 0:
        if (route->resource_100 != 0) {
            texture_cache_register_list(route->resource_100);
        }
        if (route->controller_1C8->parameters_10->option_count_00 < 12) {
            debug_print_compiled_out(player_wake_sprites_message);
        }
        task->state_19++;
        /* fall through */
    case 1:
        dx = player_actor->position_38.x - player_actor->target_104.x;
        dy = player_actor->position_38.z - player_actor->target_104.z;
        distance = math_signed_sqrt(dx * dx + dy * dy);
        flags = player_actor->collision_1B8->flags_24;
        kind = (flags & 0x7F00) >> 8;
        if (((flags & 0xFF00) >> 8) != 0 && kind == spec->kind_0C) {
            base_x = spec->scale_x_24;
            scale_x = (lbl_8034B5E0 - base_x) * (lbl_8034B5E4 * (f32)game_rand()) + base_x;
            base_y = spec->scale_y_28;
            scale_y = (lbl_8034B5E0 - base_y) * (lbl_8034B5E4 * (f32)game_rand()) + base_y;
            memcpy(&position, &player_actor->position_38, sizeof(position));
            ground_floor_position(&position, player_actor->collision_1B8);
            if (!(player_actor->position_38.y < position.y) &&
                !(player_actor->position_38.y > position.y + spec->band_08) &&
                distance > spec->distance_04 &&
                lbl_8034B5E4 * (f32)game_rand() < spec->chance_00) {
                child = task_create_payload_after_parent(task, swinging_sprite_step, 0x54);
                if (child != 0) {
                    child->record_24 = &child->effect_40;
                    effect = &child->effect_40;
                    effect->angle_18 = player_actor->angle_48;
                    effect->velocity_x_2C = spec->speed_18 * -angle_cosine_16bit(player_actor->angle_48);
                    effect->velocity_z_34 = spec->speed_18 * angle_sine_16bit(player_actor->angle_48);
                    effect->turn_40 = spec->turn_10;
                    effect->x_08 = scale_x * (effect->velocity_x_2C * spec->spread_1C) + player_actor->position_38.x;
                    effect->y_0C = position.y;
                    effect->z_10 = scale_x * (effect->velocity_z_34 * spec->spread_1C) + player_actor->position_38.z;
                    effect->resource_00 = route->resource_100;
                    effect->model_04 = model_chunk_skip_known_header(route->model_E4);
                    effect->life_48 = spec->life_14;
                    effect->stretch_38 = scale_y * (distance * spec->stretch_20);
                    effect->sound_4C = &route->sound_20C;
                    effect->side_50 = 1;
                    effect->fade_3C = spec->fade_2C;
                    child->depth_20 = lbl_8034B5E8;
                }
                child = task_create_payload_after_parent(task, swinging_sprite_step, 0x54);
                if (child != 0) {
                    child->record_24 = &child->effect_40;
                    effect = &child->effect_40;
                    effect->angle_18 = player_actor->angle_48;
                    effect->velocity_x_2C = spec->speed_18 * angle_cosine_16bit(player_actor->angle_48);
                    effect->velocity_z_34 = spec->speed_18 * -angle_sine_16bit(player_actor->angle_48);
                    effect->turn_40 = -spec->turn_10;
                    effect->x_08 = scale_x * (effect->velocity_x_2C * spec->spread_1C) + player_actor->position_38.x;
                    effect->y_0C = position.y;
                    effect->z_10 = scale_x * (effect->velocity_z_34 * spec->spread_1C) + player_actor->position_38.z;
                    effect->resource_00 = route->resource_100;
                    effect->model_04 = model_chunk_skip_known_header(route->model_E4);
                    effect->life_48 = spec->life_14;
                    effect->stretch_38 = scale_y * (distance * spec->stretch_20);
                    effect->sound_4C = &route->sound_20C;
                    effect->side_50 = 0;
                    effect->fade_3C = spec->fade_2C;
                    child->depth_20 = lbl_8034B5E8;
                }
            }
        }
        break;
    case 0xFF:
        if (route->resource_100 != 0) {
            texture_cache_release_list(route->resource_100, 0);
        }
        if (route->handle_23C != 0) {
            sound_request_stop_by_id(route->handle_23C);
            route->handle_23C = 0;
        }
        route_task_release(task);
        return;
    }

    if (route->sound_20C != 0) {
        if (route->handle_23C == 0) {
            route->handle_23C = sound_effect_play(8, 5, 0x10);
        }
        route->sound_20C = 0;
    } else {
        if (route->handle_23C != 0) {
            sound_request_stop_by_id(route->handle_23C);
            route->handle_23C = 0;
        }
    }
}
