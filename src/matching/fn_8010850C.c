typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;

struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    RouteObject* route_24;
};

struct RouteObject {
    u8 pad_00[0x190];
    f32 value_190;
    u8 pad_194[0x4];
    s32 mode_198;
    u8 pad_19C[0x70];
    s32 index_20C;
    u8 pad_210[0x3C];
    f32 value_24C;
};

extern u32 event_flag_bits[];
extern f32 lbl_80349BB8;
extern void route_task_release_models(RouteTask* task);
extern s32 fade_layer_object_shown(RouteObject* route);
extern s32 actor_poll_sync_record(RouteObject* route);
extern void route_object_draw_with_textures(RouteObject* route);
extern void actor_switch_motion(s32 target, RouteObject* route, f32 phase);
extern s32 one_motion_actor_setup(RouteObject* route);

void one_motion_actor_task(RouteTask* task) {
    RouteObject* route;
    s32 result;

    route = task->route_24;
    fade_layer_object_shown(route);

    if (task->state_19 >= 1 && task->state_19 <= 3) {
        result = actor_poll_sync_record(route);
        switch (result) {
        case 1:
            actor_switch_motion(0, route, route->value_24C);
            result = 2;
            break;
        case 2:
            actor_switch_motion(0, route, -route->value_24C);
            route->value_190 = lbl_80349BB8;
            result = 3;
            break;
        default:
            result = -1;
            break;
        }
        if ((s8)result > 0) {
            task->state_19 = (u8)result;
        }
    }

    switch (task->state_19) {
    case 0:
    case 0xFE:
        task->state_19 = (u8)one_motion_actor_setup(route);
        break;
    case 1:
        route_object_draw_with_textures(route);
        break;
    case 2:
        route_object_draw_with_textures(route);
        if (route->mode_198 == 1) {
            if (route->index_20C >= 1536) {
                event_flag_bits[(u32)route->index_20C >> 5] |= 1u << (route->index_20C & 0x1f);
            }
            actor_switch_motion(0, route, -route->value_24C);
            route->value_190 = lbl_80349BB8;
            task->state_19 = 3;
        }
        break;
    case 3:
        route_object_draw_with_textures(route);
        break;
    default:
        route_task_release_models(task);
        break;
    }
}
