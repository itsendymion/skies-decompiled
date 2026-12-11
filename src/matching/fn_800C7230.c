typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct PlayerCentredObjectTaskTask PlayerCentredObjectTaskTask;
typedef struct PlayerCentredObjectTaskRoute PlayerCentredObjectTaskRoute;

struct PlayerCentredObjectTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    PlayerCentredObjectTaskRoute *route_24;
};

struct PlayerCentredObjectTaskRoute {
    u8 pad_000[0x8];
    u32 field_008;
    u8 pad_00C[0x0C];
    u32 field_018;
    u8 pad_01C[0x10];
    u32 field_02C;
    u8 pad_030[0x8];
    f32 field_038;
    f32 field_03C;
    f32 field_040;
    u8 pad_044[0xBC];
    void *resource_100;
    u8 pad_104[0x72];
    u16 field_176;
};

typedef struct PlayerCentredObjectTaskGlobal {
    u8 pad_00[0x38];
    f32 field_038;
    f32 field_03C;
    f32 field_040;
} PlayerCentredObjectTaskGlobal;

extern const f32 lbl_8034917C;
extern const f32 lbl_803491A4;
extern const f32 lbl_803491A8;
extern f32 fog_near;
extern f32 fog_far;
extern PlayerCentredObjectTaskGlobal *player_actor;
extern u8 scene_lights[];

extern void clip_planes_push(PlayerCentredObjectTaskTask *task);
extern void clip_planes_set(f32 x, f32 y);
extern void clip_planes_pop(void);
extern void scene_light_restore_set(void);
extern void scene_light_save_set(void);
extern void scene_light_set_ambient(f32 x, f32 y, f32 z);
extern void route_object_draw_plain_wrapped(PlayerCentredObjectTaskRoute *route);
extern void route_task_release(PlayerCentredObjectTaskTask *task);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void texture_cache_register_list(void *resource);
extern void view_set_near_far(f32 x, f32 y);

void player_centred_object_task(PlayerCentredObjectTaskTask *task)
{
    PlayerCentredObjectTaskRoute *route;

    clip_planes_push(task);
    fog_near = lbl_803491A4;
    fog_far = lbl_8034917C;
    view_set_near_far(lbl_803491A4, lbl_8034917C);
    clip_planes_set(lbl_803491A4, lbl_803491A8);

    route = task->route_24;
    switch (task->state_19) {
    case 0:
        if (route->resource_100 != 0) {
            texture_cache_register_list(route->resource_100);
        }
        route->field_176 = 4;
        route->field_176 = 3;
        route->field_176 = 0;
        route->field_018 = 0x100;
        route->field_02C = 0;
        route->field_008 = 0;
        task->state_19 = 1;
        break;
    case 1:
        if (player_actor != 0) {
            route->field_038 = player_actor->field_038;
            route->field_03C = player_actor->field_03C;
            route->field_040 = player_actor->field_040;
        }
        scene_light_save_set();
        scene_light_set_ambient(
            *(f32 *)(scene_lights + 0x94),
            *(f32 *)(scene_lights + 0x98),
            *(f32 *)(scene_lights + 0x9C));
        route_object_draw_plain_wrapped(route);
        scene_light_restore_set();
        break;
    case 0xFF:
        if (route->resource_100 != 0) {
            texture_cache_release_list(route->resource_100, 0);
        }
        route_task_release(task);
        break;
    case 0xFE:
        break;
    }

    clip_planes_pop();
}
