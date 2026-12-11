typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct LobbedProjectileFlameTaskTask LobbedProjectileFlameTaskTask;
typedef struct LobbedProjectileFlameTaskRoute LobbedProjectileFlameTaskRoute;
typedef struct LobbedProjectileFlameTaskResource LobbedProjectileFlameTaskResource;
typedef struct LobbedProjectileFlameTaskAnimation LobbedProjectileFlameTaskAnimation;

struct LobbedProjectileFlameTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    LobbedProjectileFlameTaskRoute *route_24;
};

struct LobbedProjectileFlameTaskResource {
    u8 pad_00[0x18];
    s16 frame_count_18;
};

struct LobbedProjectileFlameTaskAnimation {
    s16 frame;
};

struct LobbedProjectileFlameTaskRoute {
    u8 pad_000[0x1C];
    float field_01C;
    u8 pad_020[0x18];
    float position_038[3];
    u32 field_044;
    u32 field_048;
    u32 field_04C;
    u8 pad_050[0x94];
    void *field_E4;
    u8 pad_E8[0x18];
    void *field_100;
    u8 pad_104[0x6A];
    s16 field_16E;
    u8 pad_170[0x10];
    s32 field_180;
    s32 field_184;
    u8 pad_188[0x24];
    void *field_1AC;
    void *field_1B0;
    u8 pad_1B4[0x4E];
    s16 mode_202;
};

typedef struct LobbedProjectileFlameTaskSource {
    u8 pad_000[0x38];
    float position_038[3];
    u32 field_044;
    u32 field_048;
    u32 field_04C;
    u8 pad_050[0x134];
    s32 field_184;
} LobbedProjectileFlameTaskSource;

typedef struct LobbedProjectileFlameTaskState {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 pad_19[0x0B];
    LobbedProjectileFlameTaskSource *source_24;
} LobbedProjectileFlameTaskState;

__declspec(section ".sdata") extern u8 uv_manager[];
extern s32 game_rand(void);
__declspec(section ".sdata2") extern const float lbl_803492C8;
extern void route_task_release_models(LobbedProjectileFlameTaskTask *task);
extern int object_textures_register(LobbedProjectileFlameTaskRoute *route);
extern void field_object_select_model(LobbedProjectileFlameTaskRoute *route, int index);
extern void *texture_slot_acquire(void *manager, void *key, void *resource,
                         void *other, void *point);
extern void *texture_slot_allocate_placeholder(void);
extern void route_update_simple_draw_and_animate(LobbedProjectileFlameTaskRoute *route);

void lobbed_projectile_flame_task(LobbedProjectileFlameTaskTask *task) {
    LobbedProjectileFlameTaskState *state;
    LobbedProjectileFlameTaskRoute *route;
    LobbedProjectileFlameTaskSource *source;

    state = *(LobbedProjectileFlameTaskState **)((u8 *)task + 0x08);
    route = task->route_24;
    if ((state->flags_18 & 0x40) == 0) {
        source = state->source_24;
        if (source->field_184 != 0) {
            task->state_19 = 0xFF;
        }
    } else {
        source = 0;
        task->state_19 = 0xFF;
    }

    switch (task->state_19) {
    case 0:
    case 0xFE:
        field_object_select_model(route, route->mode_202 + 4);
        if (object_textures_register(route) != 0) {
            s16 point[2];

            point[1] = 0x20;
            point[0] = 0x20;
            route->field_1AC = texture_slot_acquire(uv_manager, route->field_E4,
                                           route->field_100,
                                           route->field_100, point);
            route->field_1B0 = texture_slot_allocate_placeholder();

            if (route->field_1AC != 0 && route->field_1B0 != 0) {
                ((LobbedProjectileFlameTaskAnimation *)route->field_1B0)->frame =
                    (s16)(((float)game_rand() * lbl_803492C8) *
                          (float)(((LobbedProjectileFlameTaskResource *)route->field_1AC)
                                      ->frame_count_18 - 1));
            }
        }
        route->field_16E = 0;
        task->state_19 = 1;
        break;

    case 1:
        route->position_038[0] = source->position_038[0];
        route->position_038[1] = source->position_038[1];
        route->position_038[2] = source->position_038[2];
        route->field_044 = source->field_044;
        route->field_048 = source->field_048;
        route->field_04C = source->field_04C;
        route_update_simple_draw_and_animate(route);

        if (route->field_1AC != 0 && route->field_1B0 != 0) {
            ((LobbedProjectileFlameTaskAnimation *)route->field_1B0)->frame++;
            if (((LobbedProjectileFlameTaskAnimation *)route->field_1B0)->frame >=
                ((LobbedProjectileFlameTaskResource *)route->field_1AC)->frame_count_18) {
                ((LobbedProjectileFlameTaskAnimation *)route->field_1B0)->frame = 0;
            }
        }
        break;

    default:
        route_task_release_models(task);
        break;
    }
}
