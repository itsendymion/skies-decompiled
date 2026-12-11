typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScrollingFloorFollowerTaskRoute {
    u8 pad_000[0x2C];
    u32 field_02C;
    u8 pad_030[8];
    f32 field_038;
    f32 field_03C;
    f32 field_040;
    u8 pad_044[4];
    u32 field_048;
    u8 pad_04C[0x98];
    void *field_0E4;
    u8 pad_0E8[0x18];
    void *resource_100;
    u8 pad_104[0x72];
    u16 field_176;
    u8 pad_178[0xD4];
    f32 field_24C;
    f32 field_250;
} ScrollingFloorFollowerTaskRoute;

typedef struct ScrollingFloorFollowerTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    ScrollingFloorFollowerTaskRoute *route_24;
} ScrollingFloorFollowerTaskTask;

typedef struct ScrollingFloorFollowerTaskGlobal {
    u8 pad_000[0x38];
    f32 field_038;
    u8 pad_03C[4];
    f32 field_040;
    u8 pad_044[0xC0];
    f32 field_104;
    u8 pad_108[4];
    f32 field_10C;
} ScrollingFloorFollowerTaskGlobal;

extern f32 view_near;
extern const f32 lbl_80349154;
extern const f32 lbl_80349174;
extern f32 fog_near;
extern f32 fog_far;
extern ScrollingFloorFollowerTaskGlobal *player_actor;

extern void clip_planes_push(ScrollingFloorFollowerTaskTask *task);
extern void clip_planes_pop(void);
extern void route_object_draw_plain_wrapped(ScrollingFloorFollowerTaskRoute *route);
extern void texcoord_translate_tree(void *object, int first, int second, int mode);
extern void route_task_release(ScrollingFloorFollowerTaskTask *task);
extern void texture_cache_release_list(void *resource, int mode);
extern void texture_cache_register_list(void *resource);
extern f32 math_round_toward_zero(f32 value);
extern void view_set_near_far(f32 first, f32 second);

void scrolling_floor_follower_task(ScrollingFloorFollowerTaskTask *task)
{
    ScrollingFloorFollowerTaskRoute *route;
    f32 first;
    f32 second;
    int direction;

    clip_planes_push(task);
    fog_near = view_near;
    fog_far = lbl_80349174;
    view_set_near_far(view_near, lbl_80349174);

    route = task->route_24;
    switch (task->state_19) {
    case 0:
        if (route->resource_100 != 0) {
            texture_cache_register_list(route->resource_100);
        }
        route->field_02C = 0;
        route->field_176 = 1;
        route->field_24C = lbl_80349154;
        route->field_250 = lbl_80349154;
        route->field_048 = 0;
        task->state_19 = 1;
        break;
    case 1:
        route->field_038 = player_actor->field_038;
        route->field_040 = player_actor->field_040;
        route->field_24C += player_actor->field_038 - player_actor->field_104;
        route->field_250 -= player_actor->field_040 - player_actor->field_10C;

        first = math_round_toward_zero(route->field_24C);
        route->field_24C -= first;
        second = math_round_toward_zero(route->field_250);
        route->field_250 -= second;

        direction = -1;
        if (first != 0.0f && second != 0.0f) {
            direction = 2;
        } else if (first != 0.0f) {
            direction = 0;
        } else if (second != 0.0f) {
            direction = 1;
        }
        if (direction != -1) {
            texcoord_translate_tree(route->field_0E4, (int)first, (int)second, direction);
        }
        route_object_draw_plain_wrapped(route);
        break;
    case 0xFE:
        break;
    case 0xFF:
        if (route->resource_100 != 0) {
            texture_cache_release_list(route->resource_100, 0);
        }
        route_task_release(task);
        break;
    }

    clip_planes_pop();
}
