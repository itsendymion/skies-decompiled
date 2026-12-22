typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct FieldRippleTaskVec3 {
    f32 x;
    f32 y;
    f32 z;
} FieldRippleTaskVec3;

typedef struct FieldRippleTaskSpec {
    u32 option_count_00;
    f32 chance_04;
    f32 distance_08;
} FieldRippleTaskSpec;

typedef struct FieldRippleTaskController {
    u8 pad_00[0x10];
    FieldRippleTaskSpec *spec_10;
    u8 pad_14[0x0C];
    void *resource_20;
} FieldRippleTaskController;

typedef struct FieldRippleTaskRoute {
    u8 pad_00[0x1C8];
    FieldRippleTaskController *controller_1C8;
    u8 pad_1CC[0x40];
    s32 sound_20C;
    s32 spawned_210;
    u8 pad_214[0x28];
    s32 handle_23C;
} FieldRippleTaskRoute;

typedef struct FieldRippleTaskEntity {
    u8 pad_00[0x38];
    FieldRippleTaskVec3 position_38;
    u8 pad_44[0xC0];
    FieldRippleTaskVec3 target_104;
    u8 pad_110[0xA8];
    void *collision_1B8;
} FieldRippleTaskEntity;

typedef struct FieldRippleTaskEffect {
    void *resource_00;
    u8 pad_04[0x60];
    FieldRippleTaskVec3 position_64;
    u8 pad_70[4];
    u32 flags_74;
    u8 pad_78[4];
    f32 scale_7C;
    f32 scale_80;
    f32 scale_84;
    s32 life_88;
} FieldRippleTaskEffect;

typedef struct FieldRippleTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    void *record_24;
    u8 pad_28[0x18];
    FieldRippleTaskEffect effect_40;
} FieldRippleTaskTask;

extern FieldRippleTaskEntity *player_actor;
extern const f32 lbl_8034B5E4;
extern const f32 lbl_8034B5F8;
extern const char field_ripple_message[];

extern void texture_cache_register_list(void *resource);
extern void debug_print_compiled_out(const char *format, ...);
extern f32 math_signed_sqrt(double value);
extern void *memcpy(void *destination, const void *source, u32 size);
extern s32 ground_floor_position(FieldRippleTaskVec3 *position, void *collision);
extern s32 game_rand(void);
extern FieldRippleTaskTask *task_create_payload_after_parent(FieldRippleTaskTask *parent, void *callback, s32 payload_size);
extern void field_ripple_child(void);
extern void effect_quad_init(FieldRippleTaskEffect *effect);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void sound_request_stop_by_id(s32 handle);
extern void route_task_release(FieldRippleTaskTask *task);
extern s32 sound_effect_play(s32 first, s32 second, s32 third);

void field_ripple_task(FieldRippleTaskTask *task)
{
    FieldRippleTaskRoute *route;
    FieldRippleTaskEffect *effect;
    FieldRippleTaskSpec *spec;
    FieldRippleTaskController *controller;
    FieldRippleTaskTask *child;
    FieldRippleTaskVec3 position;
    f32 distance;
    f32 dx;
    f32 dy;

    route = task->record_24;
    controller = route->controller_1C8;
    spec = controller->spec_10;
    if (player_actor == 0) {
        return;
    }
    switch (task->state_19) {
    case 0:
        if (controller->resource_20 != 0) {
            texture_cache_register_list(controller->resource_20);
        }
        if (route->controller_1C8->spec_10->option_count_00 < 4) {
            debug_print_compiled_out(field_ripple_message);
        }
        task->state_19++;
        /* fall through */
    case 1:
        dx = player_actor->position_38.x - player_actor->target_104.x;
        dy = player_actor->position_38.z - player_actor->target_104.z;
        distance = math_signed_sqrt(dx * dx + dy * dy);
        memcpy(&position, &player_actor->position_38, sizeof(position));
        ground_floor_position(&position, player_actor->collision_1B8);
        if (distance > spec->distance_08) {
            if (lbl_8034B5E4 * (f32)game_rand() > spec->chance_04) {
                child = task_create_payload_after_parent(task, field_ripple_child, 0x8C);
                if (child != 0) {
                    route->spawned_210 = 1;
                    effect = &child->effect_40;
                    child->record_24 = effect;
                    effect_quad_init(effect);
                    memcpy(&effect->position_64, &player_actor->position_38, sizeof(position));
                    effect->flags_74 = 0x4000;
                    effect->scale_84 = lbl_8034B5F8;
                    effect->scale_80 = lbl_8034B5F8;
                    effect->scale_7C = lbl_8034B5F8;
                    effect->resource_00 = route->controller_1C8->resource_20;
                    effect->life_88 = 0x3C;
                }
            }
        }
        break;
    case 0xFF:
        if (controller->resource_20 != 0) {
            texture_cache_release_list(controller->resource_20, 0);
        }
        if (route->sound_20C != 0) {
            route->sound_20C = 0;
            sound_request_stop_by_id(route->handle_23C);
        }
        route_task_release(task);
        return;
    }

    if (route->spawned_210 != 0) {
        route->spawned_210 = 0;
        if (route->sound_20C == 0) {
            route->sound_20C = 1;
            route->handle_23C = sound_effect_play(8, 5, 0x10);
        }
    } else {
        if (route->sound_20C != 0) {
            route->sound_20C = 0;
            sound_request_stop_by_id(route->handle_23C);
        }
    }
}
