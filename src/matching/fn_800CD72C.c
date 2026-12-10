typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn800CD72CTask Fn800CD72CTask;
typedef struct Fn800CD72CRoute Fn800CD72CRoute;
typedef struct Fn800CD72CResource Fn800CD72CResource;
typedef struct Fn800CD72CAnimation Fn800CD72CAnimation;

struct Fn800CD72CTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn800CD72CRoute *route_24;
};

struct Fn800CD72CResource {
    u8 pad_00[0x18];
    s16 frame_count_18;
};

struct Fn800CD72CAnimation {
    s16 frame;
};

struct Fn800CD72CRoute {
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

typedef struct Fn800CD72CSource {
    u8 pad_000[0x38];
    float position_038[3];
    u32 field_044;
    u32 field_048;
    u32 field_04C;
    u8 pad_050[0x134];
    s32 field_184;
} Fn800CD72CSource;

typedef struct Fn800CD72CState {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 pad_19[0x0B];
    Fn800CD72CSource *source_24;
} Fn800CD72CState;

__declspec(section ".sdata") extern u8 uv_manager[];
extern s32 game_rand(void);
__declspec(section ".sdata2") extern const float lbl_803492C8;
extern void route_task_release_models(Fn800CD72CTask *task);
extern int object_textures_register(Fn800CD72CRoute *route);
extern void field_object_select_model(Fn800CD72CRoute *route, int index);
extern void *texture_slot_acquire(void *manager, void *key, void *resource,
                         void *other, void *point);
extern void *texture_slot_allocate_placeholder(void);
extern void route_update_simple_draw_and_animate(Fn800CD72CRoute *route);

void lobbed_projectile_flame_task(Fn800CD72CTask *task) {
    Fn800CD72CState *state;
    Fn800CD72CRoute *route;
    Fn800CD72CSource *source;

    state = *(Fn800CD72CState **)((u8 *)task + 0x08);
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
                ((Fn800CD72CAnimation *)route->field_1B0)->frame =
                    (s16)(((float)game_rand() * lbl_803492C8) *
                          (float)(((Fn800CD72CResource *)route->field_1AC)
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
            ((Fn800CD72CAnimation *)route->field_1B0)->frame++;
            if (((Fn800CD72CAnimation *)route->field_1B0)->frame >=
                ((Fn800CD72CResource *)route->field_1AC)->frame_count_18) {
                ((Fn800CD72CAnimation *)route->field_1B0)->frame = 0;
            }
        }
        break;

    default:
        route_task_release_models(task);
        break;
    }
}
